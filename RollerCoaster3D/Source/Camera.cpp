#include <cmath>
#include "../Header/Camera.h"

static float yaw = 0.0f;      // stepeni; 0 = pravo naprijed (-Z)
static float pitch = 0.0f;    // stepeni; 0 = u ravni horizonta
static double lastX, lastY;
static bool firstMove = true; 

static const float SENSITIVITY = 0.1f;   // stepeni po pikselu

void onMouseMove(double x, double y)
{
    if (firstMove)      // nema prethodnog polozaja, pa samo zapamti ovaj
    {
        lastX = x;
        lastY = y;
        firstMove = false;
    }

    yaw += (float)(x - lastX) * SENSITIVITY; // lijevo-desno misem
    pitch += (float)(lastY - y) * SENSITIVITY;   // gore-dole 
    pitch = glm::clamp(pitch, -89.0f, 89.0f);

    lastX = x;
    lastY = y;
}

glm::vec3 getLookDirection()
{
    float a = glm::radians(yaw);
    float b = glm::radians(pitch);
    return glm::vec3(sinf(a) * cosf(b), sinf(b), -cosf(a) * cosf(b));
}

void resetLook()
{
    yaw = 0.0f;
    pitch = 0.0f;
}