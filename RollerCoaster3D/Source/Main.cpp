#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "../Header/Renderer.h"
#include "../Header/Util.h"

int main()
{
    if (!glfwInit()) return endProgram("GLFW initialization failed.");
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    GLFWwindow* window = glfwCreateWindow(mode->width, mode->height, "Roller Coaster 3D", monitor, NULL);
    if (window == NULL) return endProgram("Window creation failed.");
    glfwMakeContextCurrent(window);

    if (glewInit() != GLEW_OK) return endProgram("GLEW initialization failed.");

    glfwSwapInterval(0);
    glEnable(GL_DEPTH_TEST);                 // blize tijelo zaklanja dalje

    glm::vec3 sky(0.5f, 0.75f, 0.95f);       // ujedno provjera da GLM radi
    glClearColor(sky.r, sky.g, sky.b, 1.0f);

    const double targetFrameTime = 1.0 / 75.0;
    double lastTime = glfwGetTime();

    initRenderer();

    while (!glfwWindowShouldClose(window))
    {
        double frameStart = glfwGetTime();
        float dt = (float)(frameStart - lastTime);   
        if (dt > 0.05f) dt = 0.05f;
        lastTime = frameStart;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);   

        float aspect = (float)mode->width / mode->height;
        glm::mat4 projection = glm::perspective(glm::radians(60.0f), aspect, 0.1f, 500.0f);
        glm::mat4 view = glm::lookAt(
            glm::vec3(4, 3, 6),     // gdje je kamera
            glm::vec3(0, 0, 0),     // u sta gleda
            glm::vec3(0, 1, 0));    // sta je "gore"
        setCamera(view, projection);

        glm::mat4 model(1.0f);
        model = glm::rotate(model, (float)glfwGetTime(), glm::vec3(0, 1, 0));
        model = glm::scale(model, glm::vec3(2.0f));
        drawCube(model);

        glfwSwapBuffers(window);
        glfwPollEvents();
        while (glfwGetTime() - frameStart < targetFrameTime) {}
    }

    destroyRenderer();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}