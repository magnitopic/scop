#ifndef CONTROLS_HPP_
#define CONTROLS_HPP_

#include "Vec3.hpp"

struct GLFWwindow;

class Controls
{
public:
	Vec3 offset;   // translation of the object (world units)
	Vec3 rotation; // rotation angles around X, Y and Z (radians)
	bool autoSpin;
	float spinSpeed; // radians per second around Y

	Controls();
	Controls(const Controls &copy);
	Controls &operator=(const Controls &assign);
	~Controls();

	void attach(GLFWwindow *window);
	void update(GLFWwindow *window, float dt);
	void reset();
	static void printHelp();

private:
	bool _rotating; // left mouse button held
	bool _panning;  // right mouse button held
	double _lastX;
	double _lastY;

	static Controls *get(GLFWwindow *window);
	static void keyCallback(GLFWwindow *window, int key, int scancode, int action, int mods);
	static void charCallback(GLFWwindow *window, unsigned int codepoint);
	static void mouseButtonCallback(GLFWwindow *window, int button, int action, int mods);
	static void cursorPosCallback(GLFWwindow *window, double x, double y);
	static void scrollCallback(GLFWwindow *window, double xoffset, double yoffset);
};

#endif
