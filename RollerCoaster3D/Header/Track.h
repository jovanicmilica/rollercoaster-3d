#pragma once
#include <glm/glm.hpp>

void buildTrack();
void drawTrack();
float getTrackLength();
glm::vec3 getTrackPointAt(float s);

// Matrica koja objekat stavi u tacku pos i okrene ga u smjeru dir
glm::mat4 makeFrame(const glm::vec3& pos, const glm::vec3& dir);