#pragma once
#include <glm/glm.hpp>

void initRenderer();
void setCamera(const glm::mat4& view, const glm::mat4& projection);
void drawCube(const glm::mat4& model);
void destroyRenderer(); 
