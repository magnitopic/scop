/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/10 20:20:23 by alaparic          #+#    #+#             */
/*   Updated: 2026/07/22 00:33:15 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/Object.hpp"
#include "../include/Shader.hpp"
#include "../include/Controls.hpp"
#include "../include/Mesh.hpp"
#include "../include/Texture.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include <cmath>
#include <algorithm>

static const float FADE_SECONDS = 1.0f;
static const char *DEFAULT_TEXTURE = "textures/colours.bmp";

static void renderLoop(GLFWwindow *window, const Object &obj, const std::string &texturePath,
					   Controls &controls)
{
	Shader shader("src/shaders/basic.vert", "src/shaders/basic.frag");
	Mesh mesh(obj);
	Texture texture(texturePath);

	float scale = 2.0f / obj.size;
	float textureMix = 0.0f; // 0: grey faces, 1: texture
	Mat4 view = Mat4::lookAt(Vec3(0.0f, 0.0f, 5.0f), Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));

	float last = glfwGetTime();
	while (!glfwWindowShouldClose(window))
	{
		float now = glfwGetTime();
		float delta = now - last;
		last = now;

		controls.update(window, delta);

		// Move textureMix a small step towards its target every frame
		float step = delta / FADE_SECONDS;
		textureMix = controls.textured ? std::min(textureMix + step, 1.0f)
									   : std::max(textureMix - step, 0.0f);

		// Read every frame so resizing the window keeps the proportions.
		// On Retina screens the framebuffer is bigger than the window.
		int width, height;
		glfwGetFramebufferSize(window, &width, &height);
		if (width == 0 || height == 0) // minimized
		{
			glfwWaitEvents();
			continue;
		}
		glViewport(0, 0, width, height);
		Mat4 projection = Mat4::perspective(0.785f, static_cast<float>(width) / height, 0.1f, 100.0f);

		Mat4 model = Mat4::translate(controls.offset) * Mat4::rotateX(controls.rotation.x) * Mat4::rotateY(controls.rotation.y) * Mat4::rotateZ(controls.rotation.z) * Mat4::scale(Vec3(scale, scale, scale)) * Mat4::translate(obj.center * -1.0f);

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		shader.use();
		shader.setMat4("model", model);
		shader.setMat4("view", view);
		shader.setMat4("projection", projection);
		shader.setInt("image", 0); // texture unit 0
		shader.setFloat("textureMix", textureMix);
		texture.bind();
		// wireframe mode
		glPolygonMode(GL_FRONT_AND_BACK, controls.wireframe ? GL_LINE : GL_FILL);
		mesh.draw();

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteProgram(shader.ID);
}

static int loadModel(const Object &obj, const std::string &texturePath)
{
	Controls controls;

	if (!glfwInit())
	{
		std::cerr << "Failed to initialize GLFW" << std::endl;
		return 1;
	}
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

	GLFWwindow *window = glfwCreateWindow(800, 600, "scop", NULL, NULL);
	if (window == NULL)
	{
		std::cerr << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return 1;
	}
	glfwMakeContextCurrent(window);
	controls.attach(window);
	Controls::printHelp();

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cerr << "Failed to initialize GLAD" << std::endl;
		return 1;
	}

	glEnable(GL_DEPTH_TEST);
	glClearColor(0.07f, 0.13f, 0.17f, 1.0f);

	int status = 0;
	try
	{
		renderLoop(window, obj, texturePath, controls);
	}
	catch (const std::exception &e)
	{
		std::cerr << "\033[0;31mError: " << e.what() << "\033[0m" << std::endl;
		status = 1;
	}

	glfwDestroyWindow(window);
	glfwTerminate();
	return status;
}

int main(int argc, char **argv)
{
	if (argc <= 1 || argc > 3)
	{
		std::cerr << "Usage: " << argv[0] << " <model>.obj [texture.bmp]" << std::endl;
		return (-1);
	}
	std::cout << "Loading model: " << argv[1] << std::endl;
	std::string texturePath = argc == 3 ? argv[2] : DEFAULT_TEXTURE;
	std::cout << "Texture: " << texturePath << std::endl;

	Object obj;

	try
	{
		obj.parser(argv[1]);
	}
	catch (const std::exception &e)
	{
		std::cerr << "\033[0;31mError: " << e.what() << "\033[0m" << std::endl;
		return (1);
	}

	return loadModel(obj, texturePath);
}
