#pragma once
#include <glm/glm.hpp>

void onMouseMove(double x, double y);   // poziva se kad se mis pomjeri
glm::vec3 getLookDirection();           // kuda kamera trenutno gleda
void resetLook();    // vrati pogled pravo naprijed