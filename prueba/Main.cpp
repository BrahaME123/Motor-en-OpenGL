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

using namespace std;
bool firstMouse = true;
int window_Width = 1320.0f;
int window_Height = 800.0f;
float lastX = 400;
float lastY = 300;
float deltaTime = 0.0f;
float lastFrame = 0.0f;
Camera camera;


void framebuffer_size_callback(GLFWwindow* window, int Width, int Height) {
	window_Height = Height;
	window_Width = Width;
	glViewport(0,0,Width,Height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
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
void processInput(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
	{
		glfwSetWindowShouldClose(window, true);
	}
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		camera.ProcessKeyboard(FORWARD, deltaTime);
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		camera.ProcessKeyboard(LEFT, deltaTime);
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
		camera.ProcessKeyboard(BACKWARD, deltaTime);
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		camera.ProcessKeyboard(RIGHT, deltaTime);
	}

}




int main() {
	if (!glfwInit())
	{
		cout << "ERROR::LOADING_GLFW" << endl;
		return -1;
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	GLFWwindow* window = glfwCreateWindow(window_Width, window_Height, "TITULO", nullptr, nullptr);
	if (!window)
	{
		cout << "ERROR::FAILED_TO_CREATE_WINDOW\n" << endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		cout << "ERROR:LOADING_GLAD\n" << endl;
		return -1;	
	}

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetCursorPosCallback(window,mouse_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	
	float vertices[] = {
				  -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
	-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

	-0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
	 0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
	-0.5f,  0.5f,  0.5f,  0.0f,  0.0f, 1.0f,
	-0.5f, -0.5f,  0.5f,  0.0f,  0.0f, 1.0f,

	-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	-0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
	-0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
	-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

	 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
	 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
	 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
	 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
	 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

	-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
	 0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	-0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
	-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

	-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
	 0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	-0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
	-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
	};

	unsigned int VBO, VAO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);
	
	glBindBuffer(GL_ARRAY_BUFFER,VBO);
	glBufferData(
		GL_ARRAY_BUFFER,
		sizeof(vertices),
		vertices,
		GL_STATIC_DRAW
	);
	
	glVertexAttribPointer(
		0,
		3,
		GL_FLOAT,
		GL_FALSE,
		6 * sizeof(float),
		(void*)0
	);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(
		1,
		3,
		GL_FLOAT,
		GL_FALSE,
		6 * sizeof(float),
		(void*)(3 * sizeof(float))
	);

	glEnableVertexAttribArray(1);
	glBindVertexArray(0);

	shader ourshader("shader.vs","fragment.fs");
	shader lightShader("lightShader.vs", "lightShader.fs");


	unsigned int lightVBO, lightVAO;
	glGenVertexArrays(1, &lightVAO);
	glGenBuffers(1, &lightVBO);

	glBindVertexArray(lightVAO);

	glBindBuffer(GL_ARRAY_BUFFER, lightVBO);
	glBufferData(
		GL_ARRAY_BUFFER,
		sizeof(vertices),
		vertices,
		GL_STATIC_DRAW
	);

	glVertexAttribPointer(
		0,
		3,
		GL_FLOAT,
		GL_FALSE,
		6 * sizeof(float),
		(void*)0
	);
	glEnableVertexAttribArray(0);

	glBindVertexArray(0);


	
	glEnable(GL_DEPTH_TEST );


	while (!glfwWindowShouldClose(window))
	{
		glm::vec3 lightPos = glm::vec3(1.0f, 0.0f, -(float)glfwGetTime() + sin(5.0f));

		float currentFrame = glfwGetTime();
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		glClearColor(0.0f,0.0f,0.0f,1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		processInput(window);
		
		glm::mat4 model = glm::mat4(1.0f);
		glm::mat4 view = glm::mat4(1.0f);
		glm::mat4 projection = glm::mat4(1.0f);

		
		ourshader.use();
		ourshader.setVec3("objectColor", 1.0f, 0.5f, 0.31f);
		ourshader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
		ourshader.setVec3("lightPos", lightPos);
		ourshader.setVec3("viewPos", camera.Position);
		
		ourshader.setVec3("material.ambient", 1.0f, 0.5f, 0.31f);
		ourshader.setVec3("material.diffuse", 1.0f, 0.5f, 0.31f);
		ourshader.setVec3("material.specular", 0.5f,0.5f,0.5f);
		ourshader.setFloat("material.shininess", 32.0f);
		glm::vec3 lightColor;
		lightColor.x = sin(glfwGetTime() + 3.5f);
		lightColor.y = sin(glfwGetTime() + 2.0f);
		lightColor.z = sin(glfwGetTime() + 1.5f);
		glm::vec3 diffuseCol = lightColor * glm::vec3(0.5f);
		glm::vec3 ambientCol = diffuseCol * glm::vec3(0.2f);

		ourshader.setVec3("light.ambient",0.35f,0.5f,0.35f);
		ourshader.setVec3("light.diffuse", 0.5f,0.5f,0.5f);
		ourshader.setVec3("light.specular", 1.0f, 1.0f, 1.0f);




		model = glm::translate(model, glm::vec3(0.0f,0.0f,-3.0f));
		view = camera.GetViewMatrix();
		projection = glm::perspective(glm::radians(45.0f), (float)window_Width / (float)window_Height, 0.1f, 100.0f);

		ourshader.setMat4("model",model);
		ourshader.setMat4("view",view);
		ourshader.setMat4("projection",projection);

		glBindVertexArray(VAO);
		glDrawArrays(GL_TRIANGLES,0,36);


		glBindVertexArray(0);

		lightShader.use();
	

		view = camera.GetViewMatrix();
		projection = glm::perspective(glm::radians(45.0f), (float)window_Width / (float)window_Height, 0.1f, 100.0f);

		
		lightShader.setMat4("projection",projection);
		lightShader.setMat4("view",view);

		model = glm::scale(model, glm::vec3(0.5f));
		model = glm::translate(model,lightPos);
		lightShader.setMat4("model",model);


		glBindVertexArray(lightVAO);
		glDrawArrays(GL_TRIANGLES,0,36);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	


	return 0;
}
