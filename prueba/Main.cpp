#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "shader.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <filesystem>
#include "Texture.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "Camera.h"


int window_Width = 1320;
int window_Height = 800;
bool isRunning = true;
using namespace std;
float deltaTime;
float lastFrame = 0.0f;
float rotX = 0.0f;
float rotY = 0.0f;
float rotZ = 0.0f;


float rotationSpeed = 60.0f;
Camera camera;

void framebuffer_size_callback(GLFWwindow* window,int window_Width,int window_Height ) {
	glViewport(0,0,window_Width,window_Height);
}
void processInput(GLFWwindow* window, float deltaTime) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE)) { glfwSetWindowShouldClose(window, true); }
	{

	}

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
	{
		camera.ProcessKeyboard(0, deltaTime);
		
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
	{
		camera.ProcessKeyboard(1, deltaTime);

	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
	{
		camera.ProcessKeyboard(2, deltaTime);

	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
	{
		camera.ProcessKeyboard(3, deltaTime);

	}
	

}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
	static bool firstMouse = true;
	static float lastX = 600, lastY = 400;
	
	if (firstMouse)
	{
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}
	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos;

	lastX = xpos;
	lastY = ypos;
	camera.ProcessMouseMovement(xoffset,yoffset);
}

int main() {

	if (!glfwInit())
	{
		cout << "ERROR::STARTING::GLFWINIT\n" << endl;
		return -1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(window_Width, window_Height, "Titulo", NULL, NULL);
	if (!window)
	{
		cout << "ERROR::CREATING WINDOW::ERR\n" << endl;
		glfwTerminate();
		return -1;
	}

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		cout << "ERROR::FAILED TO INITIALIZE GLAD::ERR\n" << endl;
	}

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);




	float vertices[] =
	{
		// === CARA 1 (frente) ===
		-0.5f, 0.0f, -0.5f,   0.0f, 0.0f,   0.0f, 0.447f, -0.894f,
		 0.5f, 0.0f, -0.5f,   1.0f, 0.0f,   0.0f, 0.447f, -0.894f,
		 0.0f, 0.8f,  0.0f,   0.5f, 1.0f,   0.0f, 0.447f, -0.894f,

		// === CARA 2 (derecha) ===
		  0.5f, 0.0f, -0.5f,   0.0f, 0.0f,   0.894f, 0.447f, 0.0f,
		  0.0f, 0.0f,  0.5f,   1.0f, 0.0f,   0.894f, 0.447f, 0.0f,
		  0.0f, 0.8f,  0.0f,   0.5f, 1.0f,   0.894f, 0.447f, 0.0f,

		  // === CARA 3 (izquierda) ===
		   0.0f, 0.0f,  0.5f,   0.0f, 0.0f,  -0.894f, 0.447f, 0.0f,
		  -0.5f, 0.0f, -0.5f,   1.0f, 0.0f,  -0.894f, 0.447f, 0.0f,
		   0.0f, 0.8f,  0.0f,   0.5f, 1.0f,  -0.894f, 0.447f, 0.0f,
	};


	unsigned int VBO, VAO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);


	glBindVertexArray(VAO);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	//pos
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	
	//TexCoord
	glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,8 * sizeof(float),(void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	//Normal
	glVertexAttribPointer(2,3,GL_FLOAT,GL_FALSE, 8 * sizeof(float),(void*)(5 * sizeof(float)));
	glEnableVertexAttribArray(2);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);


	//LightingCube












	shader ourShader("shader.vs", "fragment.fs");

	glEnable(GL_DEPTH_TEST);


	//TEXTURA
	Texture tex("C:/Users/gamer/source/repos/prueba/planks.png");
	
	glfwSetCursorPosCallback(window, mouse_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);


	while (!glfwWindowShouldClose(window))
	{
		float currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		glClearColor(0.0f,0.0f,0.0f,0.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		processInput(window, deltaTime);
			
		glm::mat4 model = glm::mat4(1.0f);
		
		glm::mat4 view = camera.GetViewMatrix();

		glm::mat4 projection = glm::mat4(1.0f);
		projection = glm::perspective(glm::radians(45.0f), 1320.0f / 800.0f, 0.1f,100.0f);


		ourShader.use();
		ourShader.setMat4("model", model);
		ourShader.setMat4("view", view);
		ourShader.setMat4("projection", projection);

		//Tex
		ourShader.setInt("diffuseMap",0);
		ourShader.setVec3("lightDir", glm::normalize(glm::vec3(1.0f, 1.0f, 1.0f)));
		ourShader.setVec3("lightColor", glm::vec3(1.0f,1.0f,1.0f));
		
		tex.bind(0);

		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES,0,9);
		glfwSwapBuffers(window);
		glfwPollEvents();

	}
	glfwTerminate();
	return 0;
}
