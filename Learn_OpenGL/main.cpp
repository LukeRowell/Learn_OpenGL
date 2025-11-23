#include <glad/glad.h>
#include <glfw3.h>
#include <iostream>

//Callback function to resize the viewport when the window is resized
static void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
	glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE))
		glfwSetWindowShouldClose(window, true);
}

int main()
{
	const int WIDTH = 800;
	const int HEIGHT = 600;

	//Initialize glfw
	glfwInit();

	//Hint to glfwCreateWindow that we're using OpenGL version 3.3 and we want the core profile
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	//Create the window
	GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "LearnOpenGL", NULL, NULL);

	//If window was unable to be created, terminate
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}

	//Set the current context to the newly created window
	glfwMakeContextCurrent(window);

	//Pass GLAD the function that loads the address of the OpenGL function pointers (provided by glfw via glfwGetProcAddress)
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	//Set the location of the viewport to 0,0 in the window and make it WIDTH x HEIGHT big
	glViewport(0, 0, WIDTH, HEIGHT);

	//Set the callback function to resize the viewport on window resize to framebuffer_size_callback
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	//Render loop
	while (!glfwWindowShouldClose(window))
	{
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);	//Set the default color for when the color buffer is cleared
		glClear(GL_COLOR_BUFFER_BIT);			//Clear the color buffer

		processInput(window);

		glfwSwapBuffers(window);	//Swap the back buffer to the front buffer for display
		glfwPollEvents();			//Input polling
	}

	glfwTerminate();

	return 0;
}