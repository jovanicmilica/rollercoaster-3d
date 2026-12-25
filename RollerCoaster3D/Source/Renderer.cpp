#include <GL/glew.h>
#include <vector>
#include <cstring>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
#include "../Header/Renderer.h"
#include "../Header/Util.h"
#include "../Header/model.hpp"

static unsigned int shader, cubeVAO, cubeVBO;
static int locM, locV, locP;
static int locColor, locLightPos, locLightColor, locLightIntensity, locViewPos;
static int locUseTexture, locTexture;
static int locTint;
static Shader* modelShader;
static std::vector<Model> models;
struct Strip { unsigned int vao, vbo; int count; };
static std::vector<Strip> strips;
static unsigned int overlayShader, overlayVAO, overlayVBO;

// Dodaje jednu stranu kocke: n = kuda gleda, u i v = njene ivice
static void addFace(std::vector<float>& data, glm::vec3 n, glm::vec3 u, glm::vec3 v)
{
    // dva trougla = 6 tjemena
    const float corners[6][2] = { {-1,-1}, {1,-1}, {1,1},   {-1,-1}, {1,1}, {-1,1} };

    for (const auto& c : corners)
    {
        glm::vec3 p = 0.5f * (n + u * c[0] + v * c[1]);
        data.insert(data.end(), {
            p.x, p.y, p.z,                              // pozicija
            n.x, n.y, n.z,                              // normala
            (c[0] + 1) * 0.5f, (c[1] + 1) * 0.5f });    // UV
    }
}

static void initOverlay()
{
    overlayShader = createShader("Shaders/overlay.vert", "Shaders/overlay.frag");

    float verts[] = { 0, 0,   1, 0,   1, 1,   0, 1 };    // kvadrat kao u 2D
    glGenVertexArrays(1, &overlayVAO);
    glGenBuffers(1, &overlayVBO);
    glBindVertexArray(overlayVAO);
    glBindBuffer(GL_ARRAY_BUFFER, overlayVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
}

void initRenderer()
{
    modelShader = new Shader("Shaders/basic.vert", "Shaders/basic.frag");
    shader = modelShader->ID;

    locM = glGetUniformLocation(shader, "uM");
    locV = glGetUniformLocation(shader, "uV");
    locP = glGetUniformLocation(shader, "uP");
    locColor = glGetUniformLocation(shader, "uColor");
    locLightPos = glGetUniformLocation(shader, "uLightPos");
    locLightColor = glGetUniformLocation(shader, "uLightColor");
    locLightIntensity = glGetUniformLocation(shader, "uLightIntensity");
    locViewPos = glGetUniformLocation(shader, "uViewPos");
    locUseTexture = glGetUniformLocation(shader, "uUseTexture");
    locTexture = glGetUniformLocation(shader, "uDiffMap1");
    locTint = glGetUniformLocation(shader, "uTint");
    glUseProgram(shader);
    glUniform3f(locTint, 1.0f, 1.0f, 1.0f);

    std::vector<float> data;
    addFace(data, { 0, 0, 1 }, { 1, 0, 0 }, { 0, 1, 0 });    // naprijed
    addFace(data, { 0, 0,-1 }, { -1, 0, 0 }, { 0, 1, 0 });    // nazad
    addFace(data, { 1, 0, 0 }, { 0, 0,-1 }, { 0, 1, 0 });    // desno
    addFace(data, { -1, 0, 0 }, { 0, 0, 1 }, { 0, 1, 0 });    // lijevo
    addFace(data, { 0, 1, 0 }, { 1, 0, 0 }, { 0, 0,-1 });    // gore
    addFace(data, { 0,-1, 0 }, { 1, 0, 0 }, { 0, 0, 1 });    // dolje

    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);
    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_STATIC_DRAW);

    const int stride = 8 * sizeof(float);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    initOverlay();
}

void setCamera(const glm::mat4& view, const glm::mat4& projection, const glm::vec3& eye)
{
    glUseProgram(shader);
    glUniformMatrix4fv(locV, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(locP, 1, GL_FALSE, glm::value_ptr(projection));
    glUniform3fv(locViewPos, 1, glm::value_ptr(eye));
}

void setLight(const glm::vec3& position, const glm::vec3& color, float intensity)
{
    glUseProgram(shader);
    glUniform3fv(locLightPos, 1, glm::value_ptr(position));
    glUniform3fv(locLightColor, 1, glm::value_ptr(color));
    glUniform1f(locLightIntensity, intensity);
}

void drawCube(const glm::mat4& model, const glm::vec3& color)
{
    glUseProgram(shader);
    glUniform1i(locUseTexture, 0);
    glUniformMatrix4fv(locM, 1, GL_FALSE, glm::value_ptr(model));
    glUniform3fv(locColor, 1, glm::value_ptr(color));
    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void drawTexturedCube(const glm::mat4& model, unsigned int texture)
{
    glUseProgram(shader);
    glUniform1i(locUseTexture, 1);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);
    glUniform1i(locTexture, 0);
    glUniformMatrix4fv(locM, 1, GL_FALSE, glm::value_ptr(model));
    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

int loadModel(const char* path)
{
    models.push_back(Model(path));
    return (int)models.size() - 1;
}

void drawModel(int id, const glm::mat4& model, const glm::vec3& tint)
{
    glUseProgram(shader);
    glUniform1i(locUseTexture, 1);
    glUniform3fv(locTint, 1, glm::value_ptr(tint));
    glUniformMatrix4fv(locM, 1, GL_FALSE, glm::value_ptr(model));
    models[id].Draw(*modelShader);
    glUniform3f(locTint, 1.0f, 1.0f, 1.0f);    // vrati na bijelu
}

int createStrip(const glm::vec3& center, const glm::vec3& a, const glm::vec3& b, float width)
{
    const int SEGMENTS = 24;
    const float START = glm::radians(-20.0f);    // malo iza tijela
    const float END = glm::radians(200.0f);

    std::vector<float> data;
    for (int i = 0; i <= SEGMENTS; i++)
    {
        float angle = START + (END - START) * i / SEGMENTS;
        glm::vec3 offset = a * cosf(angle) + b * sinf(angle);     // tacka na luku
        glm::vec3 tangent = b * cosf(angle) - a * sinf(angle);    // kuda traka ide
        glm::vec3 side = glm::normalize(glm::cross(tangent, offset));
        glm::vec3 normal = glm::normalize(offset);                // od tijela ka spolja

        for (float s : { -0.5f, 0.5f })    // dvije ivice trake
        {
            glm::vec3 p = center + offset + side * (s * width);
            data.insert(data.end(), { p.x, p.y, p.z, normal.x, normal.y, normal.z });
        }
    }

    Strip strip;
    strip.count = (SEGMENTS + 1) * 2;
    glGenVertexArrays(1, &strip.vao);
    glGenBuffers(1, &strip.vbo);
    glBindVertexArray(strip.vao);
    glBindBuffer(GL_ARRAY_BUFFER, strip.vbo);
    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    strips.push_back(strip);
    return (int)strips.size() - 1;
}

void drawStrip(int id, const glm::mat4& model, const glm::vec3& color)
{
    glUseProgram(shader);
    glUniform1i(locUseTexture, 0);
    glUniformMatrix4fv(locM, 1, GL_FALSE, glm::value_ptr(model));
    glUniform3fv(locColor, 1, glm::value_ptr(color));
    glBindVertexArray(strips[id].vao);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, strips[id].count);
}

void drawOverlay(const glm::vec4& rect, const glm::vec4& color, unsigned int texture)
{
    glDisable(GL_DEPTH_TEST);    // uvijek preko svega
    glEnable(GL_BLEND);          // ukljuci providnost
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glUseProgram(overlayShader);
    glUniform4fv(glGetUniformLocation(overlayShader, "uRect"), 1, glm::value_ptr(rect));
    glUniform4fv(glGetUniformLocation(overlayShader, "uColor"), 1, glm::value_ptr(color));
    glUniform1i(glGetUniformLocation(overlayShader, "uUseTexture"), texture != 0);
    glUniform1i(glGetUniformLocation(overlayShader, "uTexture"), 0);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, texture);

    glBindVertexArray(overlayVAO);
    glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

    glDisable(GL_BLEND);         // vrati kako je bilo, zbog 3D scene
    glEnable(GL_DEPTH_TEST);
}

void destroyRenderer()
{
    // kocka
    glDeleteBuffers(1, &cubeVBO);
    glDeleteVertexArrays(1, &cubeVAO);

    // pojasevi
    for (Strip& s : strips)
    {
        glDeleteBuffers(1, &s.vbo);
        glDeleteVertexArrays(1, &s.vao);
    }

    // zeleni filter i natpis
    glDeleteBuffers(1, &overlayVBO);
    glDeleteVertexArrays(1, &overlayVAO);
    glDeleteProgram(overlayShader);

    // glavni sejder
    glDeleteProgram(shader);
    delete modelShader;
}