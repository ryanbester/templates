#include <iostream>
#include <fstream>
#include <sstream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

float vertices[] = {
    0.5f,  0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
    0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
   -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f,
   -0.5f,  0.5f, 0.0f, 0.5f, 0.5f, 0.5f
};
unsigned int indices[] = {
    0, 1, 3,
    1, 2, 3
};

static void glfw_error_cb(int error_code, const char *description) {
    std::cerr << "GLFW Error " << error_code << ": " << description << std::endl;
}

static void framebuffer_size_cb(GLFWwindow *window, int width, int height) {
    glViewport(0, 0, width, height);
}

void process_input(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }

    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    } else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }
}

std::string get_file_contents(const char *file_path) {
    std::ifstream f(file_path);
    if (!f.is_open()) throw std::runtime_error("file does not exist");
    std::stringstream buf;
    buf << f.rdbuf();

    return buf.str();
}

unsigned int compile_shader(const std::string &shader_src, GLenum type) {
    unsigned int shader = glCreateShader(type);
    const char *shader_src_str = shader_src.c_str();
    glShaderSource(shader, 1, &shader_src_str, nullptr);
    glCompileShader(shader);

    int success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char info_log[512];
        glGetShaderInfoLog(shader, 512, nullptr, info_log);
        std::cerr << "Shader compilation failed: " << info_log << std::endl;
        return -1;
    }
    return shader;
}

int main() {
    glfwInit();
    glfwSetErrorCallback(glfw_error_cb);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow *window = glfwCreateWindow(800, 600, "OpenGL Rectangle", nullptr, nullptr);
    if (window == nullptr) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "Failed to initialize GLAD" << std::endl;
    }

    glViewport(0, 0, 800, 600);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_cb);

    // Shaders
    std::string vert_shader_src;
    std::string frag_shader_src;

    try {
        vert_shader_src = get_file_contents("../shaders/shader.vert");
        frag_shader_src = get_file_contents("../shaders/shader.frag");
    } catch (const std::exception &ex) {
        std::cerr << "Failed to load shaders: " << ex.what() << std::endl;
        return -1;
    }

    unsigned int vert_shader = compile_shader(vert_shader_src, GL_VERTEX_SHADER);
    if (vert_shader == -1) {
        std::cerr << "Failed to compile vertex shader" << std::endl;
        return -1;
    }

    unsigned int frag_shader = compile_shader(frag_shader_src, GL_FRAGMENT_SHADER);
    if (frag_shader == -1) {
        std::cerr << "Failed to compile fragment shader" << std::endl;
        return -1;
    }

    // Create program
    unsigned int shader_prog = glCreateProgram();
    glAttachShader(shader_prog, vert_shader);
    glAttachShader(shader_prog, frag_shader);
    glLinkProgram(shader_prog);

    int success;
    glGetProgramiv(shader_prog, GL_LINK_STATUS, &success);
    if (!success) {
        char info_log[512];
        glGetProgramInfoLog(shader_prog, 512, nullptr, info_log);
        std::cerr << "Shader program linking failed: " << info_log << std::endl;
        return -1;
    }

    glDeleteShader(vert_shader);
    glDeleteShader(frag_shader);

    unsigned int VBO, VAO, EBO;
    glGenBuffers(1, &VBO);
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), 0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), reinterpret_cast<void *>(3 * sizeof(float)));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    while (!glfwWindowShouldClose(window)) {
        process_input(window);

        glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader_prog);
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwPollEvents();
        glfwSwapBuffers(window);
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shader_prog);

    glfwTerminate();
    return 0;
}
