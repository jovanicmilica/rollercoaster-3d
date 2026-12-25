#pragma once
#include <glm/glm.hpp>

void initRenderer();
void setCamera(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& eye);
void setLight(const glm::vec3& position, const glm::vec3& color, float intensity);
void drawCube(const glm::mat4& model, const glm::vec3& color);
void drawTexturedCube(const glm::mat4& model, unsigned int texture);
int loadModel(const char* path);    // ucita model i vrati njegov redni broj
void drawModel(int id, const glm::mat4& model, const glm::vec3& tint);
// Savijena traka: center = sredina luka, a = ka jednom kraju, b = ka naprijed
int createStrip(const glm::vec3& center, const glm::vec3& a, const glm::vec3& b, float width);
void drawStrip(int id, const glm::mat4& model, const glm::vec3& color);
// rect: x, y, sirina, visina (ekran ide od -1 do 1)
void drawOverlay(const glm::vec4& rect, const glm::vec4& color, unsigned int texture = 0);
void destroyRenderer(); 
