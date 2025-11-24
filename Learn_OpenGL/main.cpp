#include <glad/glad.h>
#include <glfw3.h>
#include <iostream>

const char* vertexShaderSource = "#version 330 core\nlayout (location = 0) in vec3 aPos;\nvoid main()\n{\n    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n}\0";
const char* fragmentShaderSource = "#version 330 core\nout vec4 FragColor;\nvoid main()\n{\n    FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n}\0";

//Callback function to resize the viewport when the window is resized
static void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
	glViewport(0, 0, width, height);
}

static void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE))
		glfwSetWindowShouldClose(window, true);
}

int main()
{
	const int WIDTH = 800;
	const int HEIGHT = 600;

	float vertices[] = {
		-0.5f, -0.5f, 0.0f,
		0.5f, -0.5f, 0.0f,
		0.0f, 0.5f, 0.0f
	};

	unsigned int VBO;
	unsigned int vertexShader;
	unsigned int fragmentShader;
	unsigned int shaderProgram;
	int success;
	char infoLog[512];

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

	//Generate 1 buffer and store the reference ID in VBO
	glGenBuffers(1, &VBO);

	//Bind VBO's reference ID to the array buffer
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	//Copy the vertices into the array buffer and specify static draw
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	//Bind vertexShader's reference ID to a vertex shader
	vertexShader = glCreateShader(GL_VERTEX_SHADER);

	//Attach the shader source code to vertexShader and compile it
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);

	//Check if shader compilation was successful
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	//Bind fragmentShader's reference ID to a fragment shader
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);

	//Attach the shader source code to fragmentShader and compile it
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);

	//Check if shader compilation was successful
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	//Create a shader program in shaderProgram
	shaderProgram = glCreateProgram();

	//Attach our shaders to shaderProgram and link them 
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	//Check if program shader linking succeeded
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

	if (!success)
	{
		glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
		std::cout << "ERROR::PROGRAM::SHADER::LINKING_FAILED\n" << infoLog << std::endl;
	}

	//After glUseProgram(shaderProgram) every shader and rendering call will use this program object
	glUseProgram(shaderProgram);

	//Clean up the original shader objects as we no longer need them
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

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