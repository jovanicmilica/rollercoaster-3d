#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "../Header/Renderer.h"
#include "../Header/Util.h"
#include "../Header/Camera.h"
#include "../Header/Track.h"
#include "../Header/Vehicle.h"

static void cursorCallback(GLFWwindow* window, double x, double y)
{
    onMouseMove(x, y);
}

static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    if (action != GLFW_PRESS) return;
    if (key == GLFW_KEY_SPACE) addPassenger();
    if (key == GLFW_KEY_ENTER) startRide();
    if (key >= GLFW_KEY_1 && key <= GLFW_KEY_8) pressSeatKey(key - GLFW_KEY_1);
}

int main()
{
    if (!glfwInit()) return endProgram("GLFW initialization failed.");
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWmonitor* monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* mode = glfwGetVideoMode(monitor);
    GLFWwindow* window = glfwCreateWindow(1280, 720, "Roller Coaster 3D", NULL, NULL);
    if (window == NULL) return endProgram("Window creation failed.");
    glfwMakeContextCurrent(window);
    
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glfwSetCursorPosCallback(window, cursorCallback);
    glfwSetKeyCallback(window, keyCallback);

    if (glewInit() != GLEW_OK) return endProgram("GLEW initialization failed.");

    glfwSwapInterval(0);
    glEnable(GL_DEPTH_TEST);                 // blize tijelo zaklanja dalje

    glm::vec3 sky(0.5f, 0.75f, 0.95f);       // ujedno provjera da GLM radi
    glClearColor(sky.r, sky.g, sky.b, 1.0f);

    const double targetFrameTime = 1.0 / 75.0;
    double lastTime = glfwGetTime();

    initRenderer();
    buildTrack();
    initVehicle(loadImageToTexture("Textures/wagon.png"));

    while (!glfwWindowShouldClose(window))
    {
        double frameStart = glfwGetTime();
        float dt = (float)(frameStart - lastTime);   
        if (dt > 0.05f) dt = 0.05f;
        lastTime = frameStart;

        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, GLFW_TRUE);

        updateVehicle(dt);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);   

        float aspect = (float)mode->width / mode->height;
        
        glm::vec3 eye(-57.0f, 4.0f, 9.0f);     // visina ociju covjeka na tlu
        glm::mat4 view = glm::lookAt(eye, eye + getLookDirection(), glm::vec3(0, 1, 0));
        glm::mat4 projection = glm::perspective(glm::radians(60.0f), aspect, 0.1f, 500.0f);
        setCamera(view, projection, eye);

		// Svjetlo: pozicija, boja, intenzitet
        setLight(glm::vec3(30, 50, 30), glm::vec3(1.0f, 0.95f, 0.85f), 1.0f);

        // Tlo: kocka 200 x 1 x 200, spustena da joj gornja strana bude na y = 0
        glm::mat4 ground(1.0f);
        ground = glm::translate(ground, glm::vec3(0, -0.5f, 0));
        ground = glm::scale(ground, glm::vec3(400, 1, 400));
        drawCube(ground, glm::vec3(0.3f, 0.6f, 0.3f));

        drawTrack();
        drawVehicle();

        glfwSwapBuffers(window);
        glfwPollEvents();
        while (glfwGetTime() - frameStart < targetFrameTime) {}
    }

    destroyRenderer();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}