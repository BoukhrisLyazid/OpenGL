//-----------------------------------------------------------------------------
// This code demonstrates how to implement the Blinn-Phong lighting model for
// multiple light sources using OpenGL 3.3 or a forward compatible
// OpenGL 3.0 rendering context. 
//-----------------------------------------------------------------------------
#include <iostream>
#include <sstream>
#include <string>
#define GLEW_STATIC
#include "GL/glew.h"	// Important - this header must come before glfw3 header
#include "GLFW/glfw3.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "ShaderProgram.h"
#include "Texture2D.h"
#include "Camera.h"
#include "Mesh.h"


// Global Variables
const char* APP_TITLE = "Introduction to Modern OpenGL - Multiple Lights";
int gWindowWidth = 1024;
int gWindowHeight = 768;
GLFWwindow* gWindow = NULL;
bool gWireframe = false;
bool gFlashlightOn = true;
glm::vec4 gClearColor(0.06f, 0.06f, 0.07f, 1.0f);

FPSCamera fpsCamera(glm::vec3(0.0f, 3.5f, 10.0f));
const double ZOOM_SENSITIVITY = -3.0;
const float MOVE_SPEED = 5.0; // units per second
const float MOUSE_SENSITIVITY = 0.01f;


// Function prototypes
void glfw_onKey(GLFWwindow* window, int key, int scancode, int action, int mode);
void glfw_onFramebufferSize(GLFWwindow* window, int width, int height);
void glfw_onMouseScroll(GLFWwindow* window, double deltaX, double deltaY);
void update(double elapsedTime);
void showFPS(GLFWwindow* window);
bool initOpenGL();

//-----------------------------------------------------------------------------
// Main Application Entry Point
//-----------------------------------------------------------------------------
int main()
{
	if (!initOpenGL())
	{
		// An error occured
		std::cerr << "GLFW initialization failed" << std::endl;
		return -1;
	}

	ShaderProgram lightingShader;
	lightingShader.loadShaders("shaders/lighting_dir_point_spot.vert", "shaders/lighting_dir_point_spot.frag");

	// Load meshes and textures
	const int numModels = 50;
	Mesh mesh[numModels];
	Texture2D texture[numModels];

	mesh[0].loadOBJ("models/woodcrate.obj");
	mesh[1].loadOBJ("models/floor.obj");
	mesh[2].loadOBJ("models/lampPost.obj");
	mesh[3].loadOBJ("models/lampPost.obj");
	mesh[4].loadOBJ("models/lampPost.obj");
	mesh[5].loadOBJ("models/farmhousse.obj");
	mesh[6].loadOBJ("models/Fence1.obj");
	mesh[7].loadOBJ("models/Fence1.obj");
	mesh[8].loadOBJ("models/Fence1.obj");
	mesh[9].loadOBJ("models/Fence1.obj");
	mesh[10].loadOBJ("models/Fence1.obj");
	mesh[11].loadOBJ("models/Fence1.obj");
	mesh[12].loadOBJ("models/floor2.obj");
	mesh[13].loadOBJ("models/Tractor.obj");
	mesh[14].loadOBJ("models/Dog.obj");
	mesh[15].loadOBJ("models/Fence2.obj");
	mesh[16].loadOBJ("models/Fence2.obj");
	mesh[17].loadOBJ("models/Fence2.obj");
	mesh[18].loadOBJ("models/car.obj");
	mesh[19].loadOBJ("models/BubingaTree.obj");
	mesh[20].loadOBJ("models/BubingaTree.obj");
	mesh[21].loadOBJ("models/table.obj");
	mesh[22].loadOBJ("models/road.obj");
	mesh[23].loadOBJ("models/road.obj");
	mesh[23].loadOBJ("models/road.obj");
    mesh[24].loadOBJ("models/BubingaTree.obj");
    mesh[25].loadOBJ("models/farm3.obj");




	texture[0].loadTexture("textures/woodcrate_diffuse.jpg", true);
	texture[1].loadTexture("textures/floor.jpeg", true);
	texture[2].loadTexture("textures/lamp_post_diffuse.png", true);
	texture[3].loadTexture("textures/lamp_post_diffuse.png", true);
	texture[4].loadTexture("textures/lamp_post_diffuse.png", true);
	texture[5].loadTexture("textures/FarmHouse.png", true);
	texture[6].loadTexture("textures/Fence_BaseColor.png", true);
	texture[7].loadTexture("textures/Fence_BaseColor.png", true);
	texture[8].loadTexture("textures/Fence_BaseColor.png", true);
	texture[9].loadTexture("textures/Fence_BaseColor.png", true);
	texture[10].loadTexture("textures/Fence_BaseColor.png", true);
	texture[11].loadTexture("textures/Fence_BaseColor.png", true);
	texture[12].loadTexture("textures/floor2.png", true);
	texture[13].loadTexture("textures/Tractor_BaseColor.png", true);
	texture[14].loadTexture("textures/Tex_Beagle.png", true);
	texture[15].loadTexture("textures/Fence2.png", true);
	texture[16].loadTexture("textures/Fence2.png", true);
	texture[17].loadTexture("textures/Fence2.png", true);
	texture[18].loadTexture("textures/1377 Car.png", true);
	texture[19].loadTexture("textures/BubingaTree_BaseColor.png", true);
	texture[20].loadTexture("textures/BubingaTree_BaseColor.png", true);
	texture[21].loadTexture("textures/tables1.png", true);
	texture[22].loadTexture("textures/RoadSurface_Color.png", true);
	texture[23].loadTexture("textures/RoadSurface_Color.png", true);
    texture[24].loadTexture("textures/BubingaTree_BaseColor.png", true);
    texture[25].loadTexture("textures/1267 Farm.png", true);



	// Model positions
	glm::vec3 modelPos[] = {
		glm::vec3(3.5f, 0.0f, 0.0f),	// crate
		glm::vec3(0.0f, 0.0f, 0.0f),	// floor
		glm::vec3(7.2f, 0.0f, 4.7f),	// lamp post 1
		glm::vec3(7.2f, 0.0f, 22.0f),	// lamp post 2
		glm::vec3(21.5f, 0.0f, 5.0f),	// lamp post 3
		glm::vec3(18.0f, 0.0f, 18.0f),	// farm House
		glm::vec3(16.0f, 0.0f, 4.0f),	// Fence1
		glm::vec3(22.0f, 0.0f, 4.0f),	// Fence2
		glm::vec3(10.0f, 0.0f, 4.0f),	// Fence3
		glm::vec3(7.0f, 0.0f, 7.0f),	// Fence4
		glm::vec3(7.0f, 0.0f, 22.0f),	// Fence5
		glm::vec3(7.0f, 0.0f, 16.0f),	// Fence6
		glm::vec3(15.9f, 0.0f, 14.3f),	// floor 2
		glm::vec3(17.0f, 0.0f, -15.5f),	// Tractor
		glm::vec3(10.0f, 1.0f, 9.0f),	// Dog
		glm::vec3(20.0f, 0.0f, -10.5f),	// Fence2a
		glm::vec3(14.0f, 0.0f, -10.5f),	// Fence2b
		glm::vec3(9.0f, 0.0f, -14.6f),	// Fence2c
		glm::vec3(17.0f, 0.0f, -21.5f),	// car
		glm::vec3(17.0f, 0.0f, 2.0f),	// tree
		glm::vec3(21.0f, 0.0f, -4.0f),	// tree
		glm::vec3(14.0f, 0.0f, -1.0f),	// table
		glm::vec3(0.5f, 0.0f, -21.5f),	// road
		glm::vec3(-16.0f, 0.0f, -21.5f),	// road2
		glm::vec3(16.5f, 0.0f, -7.0f), // tree3
		glm::vec3(-9.5f, 0.0f, 15.0f) // farm3
	};

	// Model scale
	glm::vec3 modelScale[] = {
		glm::vec3(1.0f, 1.0f, 1.0f),	// crate
		glm::vec3(5.0f, 5.0f, 5.0f),	// floor
		glm::vec3(1.0f, 1.0f, 1.0f),	// lamp post 1a
		glm::vec3(1.0f, 1.0f, 1.0f),	// lamp post 2
		glm::vec3(1.0f, 1.0f, 1.0f),	// lamp post 3
		glm::vec3(0.5f, 0.5f, 0.5f),	// farm House
		glm::vec3(0.5f, 0.5f, 0.5f),	// Fence1
		glm::vec3(0.5f, 0.5f, 0.5f),	// Fence2
		glm::vec3(0.5f, 0.5f, 0.5f),	// Fence3
		glm::vec3(0.5f, 0.5f, 0.5f),	// Fence4
		glm::vec3(0.5f, 0.5f, 0.5f),	// Fence5
		glm::vec3(0.5f, 0.5f, 0.5f),	// Fence6
		glm::vec3(4.5f, 1.0f, 5.8f),    // floor 2
		glm::vec3(0.45f, 0.45f, 0.45f),    // Tractor
		glm::vec3(0.02f, 0.02f, 0.02f),   // dog
		glm::vec3(1.5f, 1.5f, 1.5f),   // Fence2a
		glm::vec3(1.5f, 1.5f, 1.5f),    // Fence2b
		glm::vec3(1.5f, 1.5f, 1.5f),    // Fence2c
		glm::vec3(0.1f, 0.1f, 0.1f),    // Fence2c
		glm::vec3(0.4f, 0.4f, 0.4f),    // tree1
		glm::vec3(0.4f, 0.4f, 0.4f),    // tree1
		glm::vec3(0.06f, 0.06f, 0.06f),    // table
		glm::vec3(0.018f, 0.018f, 0.018f),    // table
		glm::vec3(0.018f, 0.018f, 0.018f),
		glm::vec3(0.4f, 0.4f, 0.4f), // tree3
		glm::vec3(0.06f, 0.06f, 0.06f)
	};

	// Point Light positions
	glm::vec3 pointLightPos[3] = {
		glm::vec3(8.0f, 3.0f, 7.0f),
		glm::vec3(8.0f, 3.0f, 22.0f),
		glm::vec3(21.5f, 3.0f, 5.0f),
	};


	double lastTime = glfwGetTime();

	// Rendering loop
	while (!glfwWindowShouldClose(gWindow))
	{
		showFPS(gWindow);

		double currentTime = glfwGetTime();
		double deltaTime = currentTime - lastTime;

		// Poll for and process events
		glfwPollEvents();
		update(deltaTime);

		// Clear the screen
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		glm::mat4 model(1.0), view(1.0), projection(1.0);

		// Create the View matrix
		view = fpsCamera.getViewMatrix();

		// Create the projection matrix
		projection = glm::perspective(glm::radians(fpsCamera.getFOV()), (float)gWindowWidth / (float)gWindowHeight, 0.1f, 200.0f);

		// update the view (camera) position
		glm::vec3 viewPos;
		viewPos.x = fpsCamera.getPosition().x;
		viewPos.y = fpsCamera.getPosition().y;
		viewPos.z = fpsCamera.getPosition().z;


		// Must be called BEFORE setting uniforms because setting uniforms is done
		// on the currently active shader program.
		lightingShader.use();
		lightingShader.setUniform("model", glm::mat4(1.0));  // do not need to translate the models so just send the identity matrix
		lightingShader.setUniform("view", view);
		lightingShader.setUniform("projection", projection);
		lightingShader.setUniform("viewPos", viewPos);

		// Directional light
		// Direction de la lumière pour un éclairage directionnel
        lightingShader.setUniform("sunLight.direction", glm::vec3(0.0f, -0.9f, -0.17f));

        // Lumière ambiante pour éclairer toute la scène de façon douce
        lightingShader.setUniform("sunLight.ambient", glm::vec3(0.3f, 0.3f, 0.3f));

        // Lumière diffuse pour un éclairage direct plus fort
        lightingShader.setUniform("sunLight.diffuse", glm::vec3(0.1f, 0.1f, 0.1f));

        // Lumière spéculaire pour des reflets plus intenses et des surfaces brillantes
        lightingShader.setUniform("sunLight.specular", glm::vec3(1.0f, 1.0f, 1.0f));


		// Point Light 1
		lightingShader.setUniform("pointLights[0].ambient", glm::vec3(2.0, 2.0f, 2.0f));
		lightingShader.setUniform("pointLights[0].diffuse", glm::vec3(1.0f, 1.0f, 1.0f));	// green-ish light
		lightingShader.setUniform("pointLights[0].specular", glm::vec3(2.0f, 2.0f, 2.0f));
		lightingShader.setUniform("pointLights[0].position", pointLightPos[0]);
		lightingShader.setUniform("pointLights[0].constant", 1.0f);
		lightingShader.setUniform("pointLights[0].linear", 0.1f);
		lightingShader.setUniform("pointLights[0].exponent", 0.1f);

		// Point Light 2
		lightingShader.setUniform("pointLights[1].ambient", glm::vec3(0.2f, 0.2f, 0.2f));
		lightingShader.setUniform("pointLights[1].diffuse", glm::vec3(1.0f, 0.1f, 0.0f));	// red-ish light
		lightingShader.setUniform("pointLights[1].specular", glm::vec3(1.0f, 1.0f, 1.0f));
		lightingShader.setUniform("pointLights[1].position", pointLightPos[1]);
		lightingShader.setUniform("pointLights[1].constant", 1.0f);
		lightingShader.setUniform("pointLights[1].linear", 0.22f);
		lightingShader.setUniform("pointLights[1].exponent", 0.20f);

		// Point Light 3
		lightingShader.setUniform("pointLights[2].ambient", glm::vec3(0.2f, 0.2f, 0.2f));
		lightingShader.setUniform("pointLights[2].diffuse", glm::vec3(0.0f, 0.1f, 1.0f));	// blue-ish light
		lightingShader.setUniform("pointLights[2].specular", glm::vec3(1.0f, 1.0f, 1.0f));
		lightingShader.setUniform("pointLights[2].position", pointLightPos[2]);
		lightingShader.setUniform("pointLights[2].constant", 1.0f);
		lightingShader.setUniform("pointLights[2].linear", 0.22f);
		lightingShader.setUniform("pointLights[2].exponent", 0.20f);



		// Spot light
		glm::vec3 spotlightPos = glm::vec3(0.0f, 0.0f, 0.0f);

		// offset the flash light down a little
		spotlightPos.y -= 0.5f;

		lightingShader.setUniform("spotLight.ambient", glm::vec3(0.1f, 0.1f, 0.1f));
		lightingShader.setUniform("spotLight.diffuse", glm::vec3(0.8f, 0.8f, 0.8f));
		lightingShader.setUniform("spotLight.specular", glm::vec3(1.0f, 1.0f, 1.0f));
		lightingShader.setUniform("spotLight.position", spotlightPos);
		lightingShader.setUniform("spotLight.direction", fpsCamera.getLook());
		lightingShader.setUniform("spotLight.cosInnerCone", glm::cos(glm::radians(15.0f)));
		lightingShader.setUniform("spotLight.cosOuterCone", glm::cos(glm::radians(20.0f)));
		lightingShader.setUniform("spotLight.constant", 1.0f);
		lightingShader.setUniform("spotLight.linear", 0.07f);
		lightingShader.setUniform("spotLight.exponent", 0.017f);
		lightingShader.setUniform("spotLight.on", gFlashlightOn);

		// Render the scene
		for (int i = 0; i < numModels; ++i) {

            		model = glm::mat4(1.0f); // Réinitialiser la matrice modèle pour chaque mesh

        			// Appliquer des transformations spécifiques pour mesh[47]
        			if (i == 5 || i == 10 || i == 11 || i == 13 || i == 14 || i == 17 || i == 18 || i == 22 || i == 23 ) {
        				model = glm::translate(model, modelPos[i]);   // Translation
        				model = glm::rotate(model, glm::radians(270.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // Rotation
        				model = glm::scale(model, modelScale[i]);      // Échelle
        			}
        			else if (i==9){
        			model = glm::translate(model, modelPos[i]);   // Translation
                     model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // Rotation
                     model = glm::scale(model, modelScale[i]);      // Échelle
        			}
        			else {
        				model = glm::translate(model, modelPos[i]);    // Translation
        				model = glm::scale(model, modelScale[i]);      // Échelle
        			}

        			// Charger les transformations et les propriétés du matériau dans le shader
        			lightingShader.setUniform("model", model);
        			lightingShader.setUniform("material.ambient", glm::vec3(0.1f, 0.1f, 0.1f));
        			lightingShader.setUniformSampler("material.diffuseMap", 0);
        			lightingShader.setUniform("material.specular", glm::vec3(0.8f, 0.8f, 0.8f));
        			lightingShader.setUniform("material.shininess", 32.0f);

        			// Activer la texture et dessiner le mesh
        			texture[i].bind(0);
        			mesh[i].draw();
        			texture[i].unbind(0);
}

				// Swap front and back buffers
		glfwSwapBuffers(gWindow);

		lastTime = currentTime;
	}

	glfwTerminate();

	return 0;
}

//-----------------------------------------------------------------------------
// Initialize GLFW and OpenGL
//-----------------------------------------------------------------------------
bool initOpenGL()
{
	// Intialize GLFW 
	// GLFW is configured.  Must be called before calling any GLFW functions
	if (!glfwInit())
	{
		// An error occured
		std::cerr << "GLFW initialization failed" << std::endl;
		return false;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);	// forward compatible with newer versions of OpenGL as they become available but not backward compatible (it will not run on devices that do not support OpenGL 3.3


	// Create an OpenGL 3.3 core, forward compatible context window
	gWindow = glfwCreateWindow(gWindowWidth, gWindowHeight, APP_TITLE, NULL, NULL);
	if (gWindow == NULL)
	{
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return false;
	}

	// Make the window's context the current one
	glfwMakeContextCurrent(gWindow);

	// Initialize GLEW
	glewExperimental = GL_TRUE;
	if (glewInit() != GLEW_OK)
	{
		std::cerr << "Failed to initialize GLEW" << std::endl;
		return false;
	}

	// Set the required callback functions
	glfwSetKeyCallback(gWindow, glfw_onKey);
	glfwSetFramebufferSizeCallback(gWindow, glfw_onFramebufferSize);
	glfwSetScrollCallback(gWindow, glfw_onMouseScroll);

	// Hides and grabs cursor, unlimited movement
	glfwSetInputMode(gWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPos(gWindow, gWindowWidth / 2.0, gWindowHeight / 2.0);

	glClearColor(gClearColor.r, gClearColor.g, gClearColor.b, gClearColor.a);

    // Define the viewport dimensions
    int w, h;
    glfwGetFramebufferSize( gWindow, &w, &h); // For retina display
    glViewport(0, 0, w, h);
    
    //    glViewport(0, 0, gWindowWidth, gWindowHeight);

    glEnable(GL_DEPTH_TEST);

	return true;
}

//-----------------------------------------------------------------------------
// Is called whenever a key is pressed/released via GLFW
//-----------------------------------------------------------------------------
void glfw_onKey(GLFWwindow* window, int key, int scancode, int action, int mode)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);
	
	if (key == GLFW_KEY_F1 && action == GLFW_PRESS)
	{
		gWireframe = !gWireframe;
		if (gWireframe)
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		else
			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
	}

	if (key == GLFW_KEY_F && action == GLFW_PRESS)
	{
		// toggle the flashlight
		gFlashlightOn = !gFlashlightOn;
	}
}

//-----------------------------------------------------------------------------
// Is called when the window is resized
//-----------------------------------------------------------------------------
void glfw_onFramebufferSize(GLFWwindow* window, int width, int height)
{
	gWindowWidth = width;
	gWindowHeight = height;

    // Define the viewport dimensions
    int w, h;
    glfwGetFramebufferSize( gWindow, &w, &h); // For retina display
    glViewport(0, 0, w, h);
    
    //    glViewport(0, 0, gWindowWidth, gWindowHeight);

}

//-----------------------------------------------------------------------------
// Called by GLFW when the mouse wheel is rotated
//-----------------------------------------------------------------------------
void glfw_onMouseScroll(GLFWwindow* window, double deltaX, double deltaY)
{
	double fov = fpsCamera.getFOV() + deltaY * ZOOM_SENSITIVITY;

	fov = glm::clamp(fov, 1.0, 120.0);

	fpsCamera.setFOV((float)fov);
}

//-----------------------------------------------------------------------------
// Update stuff every frame
//-----------------------------------------------------------------------------
void update(double elapsedTime)
{
	// Camera orientation
	double mouseX, mouseY;

	// Get the current mouse cursor position delta
	glfwGetCursorPos(gWindow, &mouseX, &mouseY);

	// Rotate the camera the difference in mouse distance from the center screen.  Multiply this delta by a speed scaler
	fpsCamera.rotate((float)(gWindowWidth / 2.0 - mouseX) * MOUSE_SENSITIVITY, (float)(gWindowHeight / 2.0 - mouseY) * MOUSE_SENSITIVITY);

	// Clamp mouse cursor to center of screen
	glfwSetCursorPos(gWindow, gWindowWidth / 2.0, gWindowHeight / 2.0);

	// Camera FPS movement

	// Forward/backward
	if (glfwGetKey(gWindow, GLFW_KEY_W) == GLFW_PRESS)
		fpsCamera.move(MOVE_SPEED * (float)elapsedTime * fpsCamera.getLook());
	else if (glfwGetKey(gWindow, GLFW_KEY_S) == GLFW_PRESS)
		fpsCamera.move(MOVE_SPEED * (float)elapsedTime * -fpsCamera.getLook());

	// Strafe left/right
	if (glfwGetKey(gWindow, GLFW_KEY_A) == GLFW_PRESS)
		fpsCamera.move(MOVE_SPEED * (float)elapsedTime * -fpsCamera.getRight());
	else if (glfwGetKey(gWindow, GLFW_KEY_D) == GLFW_PRESS)
		fpsCamera.move(MOVE_SPEED * (float)elapsedTime * fpsCamera.getRight());

	// Up/down
	if (glfwGetKey(gWindow, GLFW_KEY_Z) == GLFW_PRESS)
		fpsCamera.move(MOVE_SPEED * (float)elapsedTime * glm::vec3(0.0f, 1.0f, 0.0f));
	else if (glfwGetKey(gWindow, GLFW_KEY_X) == GLFW_PRESS)
		fpsCamera.move(MOVE_SPEED * (float)elapsedTime * -glm::vec3(0.0f, 1.0f, 0.0f));
}

//-----------------------------------------------------------------------------
// Code computes the average frames per second, and also the average time it takes
// to render one frame.  These stats are appended to the window caption bar.
//-----------------------------------------------------------------------------
void showFPS(GLFWwindow* window)
{
	static double previousSeconds = 0.0;
	static int frameCount = 0;
	double elapsedSeconds;
	double currentSeconds = glfwGetTime(); // returns number of seconds since GLFW started, as double float

	elapsedSeconds = currentSeconds - previousSeconds;

	// Limit text updates to 4 times per second
	if (elapsedSeconds > 0.25)
	{
		previousSeconds = currentSeconds;
		double fps = (double)frameCount / elapsedSeconds;
		double msPerFrame = 1000.0 / fps;

		// The C++ way of setting the window title
		std::ostringstream outs;
		outs.precision(3);	// decimal places
		outs << std::fixed
			<< APP_TITLE << "    "
			<< "FPS: " << fps << "    "
			<< "Frame Time: " << msPerFrame << " (ms)";
		glfwSetWindowTitle(window, outs.str().c_str());

		// Reset for next average.
		frameCount = 0;
	}

	frameCount++;
}
