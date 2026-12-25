#include <cmath>
#include <vector>
#include <algorithm>
#include <glm/gtc/matrix_transform.hpp>
#include "../Header/Track.h"
#include "../Header/Renderer.h"

static std::vector<glm::vec3> trackPoints;
static std::vector<float> trackDist;       // duzina pruge od pocetka do tacke i

// Matrice racunamo jednom, a crtamo ih u svakom frejmu
static std::vector<glm::mat4> rails, sleepers, pillars;

struct Hill
{
    float center;   // gdje je vrh (0 do 1 duz pruge)
    float height;   // metri
    float width;    // udio duzine pruge
};

glm::mat4 makeFrame(const glm::vec3& pos, const glm::vec3& dir)
{
    glm::vec3 forward = glm::normalize(dir);
    glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0, 1, 0)));
    glm::vec3 up = glm::cross(right, forward);

    return glm::mat4(
        glm::vec4(right, 0),
        glm::vec4(up, 0),
        glm::vec4(-forward, 0),     // naprijed je -Z, kao kod kamere
        glm::vec4(pos, 1));
}

static void buildPoints()
{
    const int N = 600;
    const float LENGTH_X = 120.0f;
    const float BASE_Y = 1.0f;

    const Hill hills[] = {
    { 0.40f,  8.0f, 0.085f },
    { 0.62f, 12.0f, 0.085f },
    { 0.85f,  9.0f, 0.075f }
    };

    for (int i = 0; i <= N; i++)
    {
        float t = (float)i / N;

        float x = (t - 0.5f) * LENGTH_X;
        float y = BASE_Y;
        for (const Hill& hill : hills)
        {
            float d = (t - hill.center) / hill.width;
            y += hill.height * expf(-d * d);
        }
        float z = 9.0f * sinf(7.5f * t) + 3.0f * sinf(17.0f * t);   // krivudanje 

        trackPoints.push_back(glm::vec3(x, y, z));
    }

    trackDist.push_back(0.0f);
    for (size_t i = 1; i < trackPoints.size(); i++)
        trackDist.push_back(trackDist.back() + glm::distance(trackPoints[i - 1], trackPoints[i]));
}

static void buildParts()
{
    for (size_t i = 0; i + 1 < trackPoints.size(); i++)
    {
        glm::vec3 a = trackPoints[i];
        glm::vec3 b = trackPoints[i + 1];
        glm::mat4 frame = makeFrame((a + b) * 0.5f, b - a);
        float length = glm::distance(a, b);

        // Lijeva i desna sina
        for (float side : { -0.6f, 0.6f })
        {
            glm::mat4 m = glm::translate(frame, glm::vec3(side, 0, 0));
            rails.push_back(glm::scale(m, glm::vec3(0.12f, 0.12f, length + 0.05f)));
        }

        // Prag ispod sina
        if (i % 3 == 0)
        {
            glm::mat4 m = glm::translate(frame, glm::vec3(0, -0.1f, 0));
            sleepers.push_back(glm::scale(m, glm::vec3(1.6f, 0.08f, 0.25f)));
        }

        // Stub od tla do pruge
        if (i % 20 == 0)
        {
            float h = a.y - 0.15f;
            glm::mat4 m = glm::translate(glm::mat4(1.0f), glm::vec3(a.x, h * 0.5f, a.z));
            pillars.push_back(glm::scale(m, glm::vec3(0.3f, h, 0.3f)));
        }
    }
}

void buildTrack()
{
    trackPoints.clear();
    trackDist.clear();
    rails.clear();
    sleepers.clear();
    pillars.clear();

    buildPoints();
    buildParts();
}

void drawTrack()
{
    for (const glm::mat4& m : rails) drawCube(m, glm::vec3(0.8f, 0.1f, 0.1f));
    for (const glm::mat4& m : sleepers) drawCube(m, glm::vec3(0.4f, 0.25f, 0.15f));
    for (const glm::mat4& m : pillars) drawCube(m, glm::vec3(0.5f, 0.5f, 0.55f));
}

float getTrackLength()
{
    return trackDist.back();
}

// Tacka na pruzi udaljena s metara od pocetka
glm::vec3 getTrackPointAt(float s)
{
    if (s <= 0.0f) return trackPoints.front();
    if (s >= trackDist.back()) return trackPoints.back();

    size_t i = std::upper_bound(trackDist.begin(), trackDist.end(), s) - trackDist.begin();
    float t = (s - trackDist[i - 1]) / (trackDist[i] - trackDist[i - 1]);
    return glm::mix(trackPoints[i - 1], trackPoints[i], t);
}