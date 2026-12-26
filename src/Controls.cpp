/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Controls.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alaparic <alaparic@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 01:14:50 by alaparic          #+#    #+#             */
/*   Updated: 2026/12/24 12:40:29 by alaparic         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#define GLFW_INCLUDE_NONE // glad must be the only OpenGL header
#include <GLFW/glfw3.h>
#include <cmath>
#include <iostream>
#include "../include/Controls.hpp"

static const float MOVE_SPEED = 1.5f;	 // keyboard
static const float ROTATE_SPEED = -1.5f; // keyboard
static const float DRAG_ROTATE = 0.01f;	 // mouse movement
static const float DRAG_PAN = 0.005f;	 // mouse movement
static const float SCROLL_STEP = 0.25f;
static const float MIN_Z = -30.0f;
static const float MAX_Z = 3.0f;
static const float DEFAULT_SPIN = -1.0f;
static const float TWO_PI = 6.28318530718f;

static float wrapAngle(float angle)
{
	return std::fmod(angle, TWO_PI);
}

static float clampZ(float z)
{
	if (z < MIN_Z)
		return MIN_Z;
	if (z > MAX_Z)
		return MAX_Z;
	return z;
}

// Orthodox methods
Controls::Controls()
	: autoSpin(true), textured(false), wireframe(false), spinSpeed(DEFAULT_SPIN),
	  _rotating(false), _panning(false), _lastX(0.0), _lastY(0.0) {}

Controls::Controls(const Controls &copy)
{
	*this = copy;
}

Controls &Controls::operator=(const Controls &assign)
{
	if (this != &assign)
	{
		offset = assign.offset;
		rotation = assign.rotation;
		autoSpin = assign.autoSpin;
		textured = assign.textured;
		wireframe = assign.wireframe;
		spinSpeed = assign.spinSpeed;
		_rotating = assign._rotating;
		_panning = assign._panning;
		_lastX = assign._lastX;
		_lastY = assign._lastY;
	}
	return *this;
}

Controls::~Controls() {}

// Attaches the Controls instance to the window
// Controls instance is stored in the window and retrieved with get()
void Controls::attach(GLFWwindow *window)
{
	glfwSetWindowUserPointer(window, this);
	glfwSetKeyCallback(window, keyCallback);
	glfwSetCharCallback(window, charCallback);
	glfwSetMouseButtonCallback(window, mouseButtonCallback);
	glfwSetCursorPosCallback(window, cursorPosCallback);
	glfwSetScrollCallback(window, scrollCallback);
}

void Controls::reset()
{
	offset = Vec3(0.0f, 0.0f, 0.0f);
	rotation = Vec3(0.0f, 0.0f, 0.0f);
	autoSpin = true;
	spinSpeed = DEFAULT_SPIN;
}

void Controls::printHelp()
{
	std::cout << "Controls:\n"
			  << "  W / S          move up / down\n"
			  << "  A / D          move left / right\n"
			  << "  Q / E          move closer / further\n"
			  << "  Up / Down      rotate around X\n"
			  << "  Left / Right   rotate around Y\n"
			  << "  Z / X          rotate around Z\n"
			  << "  Space          pause / resume auto-spin\n"
			  << "  T              texture on / off\n"
			  << "  P              wireframe on / off\n"
			  << "  + / -          faster / slower auto-spin\n"
			  << "  R              reset position and rotation\n"
			  << "  Left drag      rotate\n"
			  << "  Right drag     move\n"
			  << "  Scroll         move closer / further\n"
			  << "  Esc            quit" << std::endl;
}

// Called once per frame: held keys and auto-spin
void Controls::update(GLFWwindow *window, float dt)
{
	float move = MOVE_SPEED * dt;
	float turn = ROTATE_SPEED * dt;

	// translation
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		offset.x += move;
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		offset.x -= move;
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		offset.y += move;
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		offset.y -= move;
	if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
		offset.z += move;
	if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
		offset.z -= move;
	offset.z = clampZ(offset.z);

	// rotation
	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
		rotation.x -= turn;
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
		rotation.x += turn;
	if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
		rotation.y -= turn;
	if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
		rotation.y += turn;
	if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
		rotation.z += turn;
	if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)
		rotation.z -= turn;

	// don't turn while user dragging the object
	if (autoSpin && !_rotating)
		rotation.y += spinSpeed * dt;

	rotation.x = wrapAngle(rotation.x);
	rotation.y = wrapAngle(rotation.y);
	rotation.z = wrapAngle(rotation.z);
}

// Callbacks

Controls *Controls::get(GLFWwindow *window)
{
	return static_cast<Controls *>(glfwGetWindowUserPointer(window));
}

void Controls::keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
	(void)scancode;
	(void)mods;
	if (action != GLFW_PRESS)
		return;

	Controls *self = get(window);
	switch (key)
	{
	case GLFW_KEY_ESCAPE:
		glfwSetWindowShouldClose(window, GLFW_TRUE);
		break;
	case GLFW_KEY_SPACE:
		self->autoSpin = !self->autoSpin;
		break;
	case GLFW_KEY_P:
		self->wireframe = !self->wireframe;
		break;
	case GLFW_KEY_T:
		self->textured = !self->textured;
		break;
	case GLFW_KEY_R:
		self->reset();
		break;
	}
}

void Controls::charCallback(GLFWwindow *window, unsigned int codepoint)
{
	Controls *self = get(window);
	if (codepoint == '+' && self->spinSpeed >= -970740)
		self->spinSpeed *= 1.5f;
	else if (codepoint == '-' && self->spinSpeed <= -0.00001f)
		self->spinSpeed /= 1.5f;
}

void Controls::mouseButtonCallback(GLFWwindow *window, int button, int action, int mods)
{
	(void)mods;
	Controls *self = get(window);
	bool pressed = (action == GLFW_PRESS);

	if (button == GLFW_MOUSE_BUTTON_LEFT)
		self->_rotating = pressed;
	else if (button == GLFW_MOUSE_BUTTON_RIGHT)
		self->_panning = pressed;

	// start measuring the drag from where the click happened,
	// otherwise the first movement would jump
	if (pressed)
		glfwGetCursorPos(window, &self->_lastX, &self->_lastY);
}

void Controls::cursorPosCallback(GLFWwindow *window, double x, double y)
{
	Controls *self = get(window);
	float dx = static_cast<float>(x - self->_lastX);
	float dy = static_cast<float>(y - self->_lastY);
	self->_lastX = x;
	self->_lastY = y;

	if (self->_rotating)
	{
		// Horizontal drag turns around Y, vertical drag around X
		self->rotation.y += dx * DRAG_ROTATE;
		self->rotation.x += dy * DRAG_ROTATE;
	}
	else if (self->_panning)
	{
		// Screen y grows downwards, world y grows upwards
		self->offset.x += dx * DRAG_PAN;
		self->offset.y -= dy * DRAG_PAN;
	}
}

void Controls::scrollCallback(GLFWwindow *window, double xoffset, double yoffset)
{
	(void)xoffset;
	Controls *self = get(window);
	self->offset.z = clampZ(self->offset.z + static_cast<float>(yoffset) * SCROLL_STEP);
}
