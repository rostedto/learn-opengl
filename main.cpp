#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <cmath>
#include "shader.hh"

using uint = unsigned int;

const float WIN_WIDTH = 800;
const float WIN_HEIGHT = 600;
const char* WIN_TITLE = "windows kaatuu";
const float MOVEMENT_SPEED = 0.05f;
const float MOUSE_SENS = 0.1;

glm::vec3 cameraPos = glm::vec3(0.0f, 0.0f, 5);
glm::vec3 cameraForward = glm::vec3(0.0f, 0.0f, -1.0f);
glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);
float cameraYaw = -90.0f;
float cameraPitch = 0;

//hiiri inputin toimivuuden takia
float lastX = WIN_WIDTH / 2.0f;
float lastY = WIN_HEIGHT / 2.0f;

bool createWindow(GLFWwindow* &window);

uint loadTexture(const char* texturePath);

void processInput(GLFWwindow *window);

void mouse_callback(GLFWwindow* window, double xpos, double ypos);
//Käsittelee ikkunan koon muutokset
void framebuffer_size_callback(GLFWwindow* window, int width, int height);

int main()
{
	//Alusta GLFW ja luo ikkuna
	GLFWwindow* window;
	if(!createWindow(window)) {
		std::cout << "Failed to create GLFW window\n";
		return EXIT_FAILURE;
	}
	//Alusta GLAD
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
	    std::cout << "Failed to initialize GLAD\n";
	    return EXIT_FAILURE;
	}
	//parit asetukset
	glViewport(0, 0, WIN_WIDTH, WIN_HEIGHT);
	glEnable(GL_DEPTH_TEST);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetCursorPosCallback(window, mouse_callback);
	stbi_set_flip_vertically_on_load(true);

	float vertices[] = {
	   //paikka               tekstuuri koordinaatit
	    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,
	     0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,

	     0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
	    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

	    -0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
	    -0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	     0.5f,  0.5f, -0.5f,  0.0f, 1.0f,

	     0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	     0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
	    -0.5f, -0.5f, -0.5f,  1.0f, 0.0f,

	    -0.5f,  0.5f,  0.5f,  1.0f, 1.0f,
	    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

	    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
	    -0.5f, -0.5f,  0.5f,  1.0f, 0.0f,
	    -0.5f,  0.5f,  0.5f,  1.0f, 1.0f,

	     0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
	     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
	     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,

	     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
	     0.5f,  0.5f,  0.5f,  0.0f, 1.0f,
	     0.5f, -0.5f,  0.5f,  0.0f, 0.0f,

	    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,
	     0.5f, -0.5f, -0.5f,  1.0f, 0.0f,
	     0.5f, -0.5f,  0.5f,  1.0f, 1.0f,

	     0.5f, -0.5f,  0.5f,  1.0f, 1.0f,
	    -0.5f, -0.5f,  0.5f,  0.0f, 1.0f,
	    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,

	    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f,
	    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f,
	     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,

	     0.5f,  0.5f,  0.5f,  1.0f, 0.0f,
	     0.5f,  0.5f, -0.5f,  1.0f, 1.0f,
	    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f
	};

	float planeVertices[] {
		-1.0f, 0.0f, -1.0f, 0.0f, 0.0f,
		-1.0f, 0.0f,  1.0f, 0.0f, 1.0f,
		 1.0f, 0.0f, -1.0f, 1.0f, 0.0f,

		-1.0f, 0.0f,  1.0f, 0.0f, 1.0f,
		 1.0f, 0.0f, -1.0f, 1.0f, 0.0f,
		 1.0f, 0.0f,  1.0f, 1.0f, 1.0f
	};

	//bufferit
	uint VBO[2];
	uint VAO[2];
	glGenBuffers(2, VBO);
	glGenVertexArrays(2, VAO);
	glBindVertexArray(VAO[0]);
	glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	//koordinaatit
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	//tekstuuri koordinaatit
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
						  (void*)(3 *  sizeof(float)));
  	glEnableVertexAttribArray(1);
	glBindVertexArray(0);

	//taso
	glBindVertexArray(VAO[1]);
	glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
	glBufferData(GL_ARRAY_BUFFER, sizeof(planeVertices), planeVertices, GL_STATIC_DRAW);
	//koordinaatit
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	//tekstuuri koordinaatit
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
						  (void*)(3 *  sizeof(float)));
  	glEnableVertexAttribArray(1);
	glBindVertexArray(0);


	uint cubeShader = shader::build("shader.vs", "cube.fs");
	uint floorShader = shader::build("shader.vs", "floor.fs");

	uint texture1 = loadTexture("textures/awesomeface.png");
	uint texture2 = loadTexture("textures/container.jpg");
	uint floorTexture = loadTexture("textures/floor.jpg");
	if (texture1 == 0 || texture2 == 0 || floorTexture == 0) {
		std::cout << "failed to load texture1\n";
		return EXIT_FAILURE;
	}
	glUseProgram(cubeShader);
	shader::setInt(cubeShader, "texture1", 0);
	shader::setInt(cubeShader, "texture2", 1);
	glUseProgram(0);

	glUseProgram(floorShader);
	shader::setInt(floorShader, "floorTexture", 0);
	glUseProgram(0);

	//Alusta yksikkömatriiseiksi
	glm::mat4 model = glm::mat4(1.0f);
	glm::mat4 view = glm::mat4(1.0f);
	glm::mat4 projection = glm::mat4(1.0f);

	//renderönti loop
	while(!glfwWindowShouldClose(window))
	{
		processInput(window);

		glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glUseProgram(cubeShader);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texture1);
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, texture2);

		model = scale(glm::mat4(1.0f), glm::vec3(3.0f));
		model = translate(model, glm::vec3(0.0f, 0.5f, 0.0f));
		shader::setMat4(cubeShader, "model", model);
		view = glm::lookAt(cameraPos, cameraPos + cameraForward, cameraUp);
		view = translate(view, glm::vec3(0.0f, -2.0f, 0.0f));
		shader::setMat4(cubeShader, "view", view);
		projection = glm::perspective(glm::radians(90.0f), WIN_WIDTH / WIN_HEIGHT, 0.1f, 100.0f);
		shader::setMat4(cubeShader, "projection", projection);
		glBindVertexArray(VAO[0]);
		glDrawArrays(GL_TRIANGLES, 0, 36);

		glUseProgram(floorShader);
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, floorTexture);
		model = glm::scale(glm::mat4(1.0f), glm::vec3(10.0f));
		shader::setMat4(floorShader, "model", model);
		shader::setMat4(floorShader, "view", view);
		shader::setMat4(floorShader, "projection", projection);
		glBindVertexArray(VAO[1]);
		glDrawArrays(GL_TRIANGLES, 0, 6);

		glUseProgram(0);
    	glfwSwapBuffers(window);
    	glfwPollEvents();
	}
	//jälkisiivous
	glDeleteVertexArrays(2, VAO);
	glDeleteBuffers(2, VBO);
	glDeleteTextures(1, &texture1);
	glDeleteTextures(1, &texture2);
	glDeleteTextures(1, &floorTexture);
	glDeleteProgram(cubeShader);
	glDeleteProgram(floorShader);
	glfwDestroyWindow(window);
	glfwTerminate();
	return EXIT_SUCCESS;
}

bool createWindow(GLFWwindow* &window)
{
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	window = glfwCreateWindow(WIN_WIDTH, WIN_HEIGHT, WIN_TITLE, NULL, NULL);
	if (window == NULL) {
		glfwTerminate();
		return false;
	} else {
		glfwMakeContextCurrent(window);
		glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
		return true;
	}
}

uint loadTexture(const char* texturePath)
{
	int width;
	int height;
	int nrChannels;
	uint textureTmp;
	GLenum format;
	glGenTextures(1, &textureTmp);
	glBindTexture(GL_TEXTURE_2D, textureTmp);
	//tekstuurien wräppäys asetukset
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
	//tekstuurien filtreröinti asetukset
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	unsigned char* data = stbi_load(texturePath, &width, &height, &nrChannels, 0);
	if (data) {
		if (nrChannels == 3) {
			format = GL_RGB;
		} else if (nrChannels == 4) {
			format = GL_RGBA;
		} else {
			std::cout << "loadTexture: unsupported number of color channels\n";
			stbi_image_free(data);
			glDeleteTextures(1, &textureTmp);
			return 0;
		}
		glTexImage2D(GL_TEXTURE_2D, 0, format, width, height,
		             0, format, GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);
		stbi_image_free(data);
		return textureTmp;
 	} else {
 		stbi_image_free(data);
 		return 0;
 	}
}

void processInput(GLFWwindow *window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		cameraPos += MOVEMENT_SPEED * glm::vec3(cameraForward.x, 0.0f, cameraForward.z);
    }
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
		cameraPos -= MOVEMENT_SPEED * glm::vec3(cameraForward.x, 0.0f, cameraForward.z);
    }
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
    	cameraPos -= glm::normalize(glm::cross(cameraForward, cameraUp)) * MOVEMENT_SPEED;
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
    	cameraPos += glm::normalize(glm::cross(cameraForward, cameraUp)) * MOVEMENT_SPEED;
	}
	if (cameraPos.x >= 10.0f) {
		cameraPos.x = 10.0f;
	}
	if (cameraPos.x <= -10.0f) {
		cameraPos.x = -10.0f;
	}
	if (cameraPos.z >= 10.0f) {
		cameraPos.z = 10.0f;
	}
	if (cameraPos.z <= -10.0f) {
		cameraPos.z = -10.0f;
	}
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    xoffset *= MOUSE_SENS;
    yoffset *= MOUSE_SENS;

    cameraYaw   += xoffset;
    cameraPitch += yoffset;

    if(cameraPitch > 89.0f) {
        cameraPitch = 89.0f;
    }
    if(cameraPitch < -89.0f) {
        cameraPitch = -89.0f;
	}
    glm::vec3 direction;
    direction.x = cos(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));
    direction.y = sin(glm::radians(cameraPitch));
    direction.z = sin(glm::radians(cameraYaw)) * cos(glm::radians(cameraPitch));
    cameraForward = glm::normalize(direction);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}
