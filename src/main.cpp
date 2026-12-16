#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
#include <glad/glad.h>
#include <GL/freeglut.h>

#define PI 3.14159265358979323846f

// ============================================================================
// 1. 3D MATH LIBRARY (Vec3, Mat4)
// ============================================================================
struct Vec3 {
    float x, y, z;
    Vec3(float x_ = 0.0f, float y_ = 0.0f, float z_ = 0.0f) : x(x_), y(y_), z(z_) {}
    Vec3 operator+(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3 operator-(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 operator*(float s) const { return Vec3(x * s, y * s, z * s); }
};

inline float dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline Vec3 cross(const Vec3& a, const Vec3& b) {
    return Vec3(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}
inline Vec3 normalize(const Vec3& v) {
    float l = std::sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    return (l > 1e-6f) ? Vec3(v.x / l, v.y / l, v.z / l) : Vec3(0.0f, 1.0f, 0.0f);
}
inline float clampf(float v, float lo, float hi) { return std::max(lo, std::min(hi, v)); }
inline float lerpf(float a, float b, float t) { return a + (b - a) * t; }
inline Vec3 lerp3(const Vec3& a, const Vec3& b, float t) { return a * (1.0f - t) + b * t; }
inline float randf(float lo, float hi) { return lo + (hi - lo) * (static_cast<float>(std::rand()) / RAND_MAX); }

struct Mat4 {
    float m[16];
    static Mat4 identity() {
        Mat4 r{};
        r.m[0] = r.m[5] = r.m[10] = r.m[15] = 1.0f;
        return r;
    }
    Mat4 operator*(const Mat4& b) const {
        Mat4 r{};
        for (int c = 0; c < 4; ++c) {
            for (int row = 0; row < 4; ++row) {
                r.m[c * 4 + row] =
                    m[0 * 4 + row] * b.m[c * 4 + 0] +
                    m[1 * 4 + row] * b.m[c * 4 + 1] +
                    m[2 * 4 + row] * b.m[c * 4 + 2] +
                    m[3 * 4 + row] * b.m[c * 4 + 3];
            }
        }
        return r;
    }
    static Mat4 translate(float x, float y, float z) {
        Mat4 r = identity();
        r.m[12] = x; r.m[13] = y; r.m[14] = z;
        return r;
    }
    static Mat4 scale(float x, float y, float z) {
        Mat4 r{};
        r.m[0] = x; r.m[5] = y; r.m[10] = z; r.m[15] = 1.0f;
        return r;
    }
    static Mat4 rotateX(float rad) {
        Mat4 r = identity();
        float c = std::cos(rad), s = std::sin(rad);
        r.m[5] = c; r.m[6] = s; r.m[9] = -s; r.m[10] = c;
        return r;
    }
    static Mat4 rotateY(float rad) {
        Mat4 r = identity();
        float c = std::cos(rad), s = std::sin(rad);
        r.m[0] = c; r.m[2] = -s; r.m[8] = s; r.m[10] = c;
        return r;
    }
    static Mat4 rotateZ(float rad) {
        Mat4 r = identity();
        float c = std::cos(rad), s = std::sin(rad);
        r.m[0] = c; r.m[1] = s; r.m[4] = -s; r.m[5] = c;
        return r;
    }
    static Mat4 perspective(float fovRad, float aspect, float nearP, float farP) {
        Mat4 r{};
        float f = 1.0f / std::tan(fovRad * 0.5f);
        r.m[0] = f / aspect;
        r.m[5] = f;
        r.m[10] = (farP + nearP) / (nearP - farP);
        r.m[11] = -1.0f;
        r.m[14] = (2.0f * farP * nearP) / (nearP - farP);
        return r;
    }
    static Mat4 ortho(float l, float r_, float b, float t, float n, float f) {
        Mat4 r = identity();
        r.m[0] = 2.0f / (r_ - l);
        r.m[5] = 2.0f / (t - b);
        r.m[10] = -2.0f / (f - n);
        r.m[12] = -(r_ + l) / (r_ - l);
        r.m[13] = -(t + b) / (t - b);
        r.m[14] = -(f + n) / (f - n);
        return r;
    }
    static Mat4 lookAt(const Vec3& eye, const Vec3& center, const Vec3& up) {
        Vec3 f = normalize(center - eye);
        Vec3 s = normalize(cross(f, up));
        Vec3 u = cross(s, f);
        Mat4 r = identity();
        r.m[0] = s.x; r.m[4] = s.y; r.m[8]  = s.z;
        r.m[1] = u.x; r.m[5] = u.y; r.m[9]  = u.z;
        r.m[2] = -f.x; r.m[6] = -f.y; r.m[10] = -f.z;
        r.m[12] = -dot(s, eye);
        r.m[13] = -dot(u, eye);
        r.m[14] =  dot(f, eye);
        return r;
    }
};

// ============================================================================
// 2. GLSL SHADERS (Shadow Depth, Phong+Shadow+Textured Scene, Sky, Particles, HUD)
// ============================================================================
const char* SHADOW_VS = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
uniform mat4 uLightSpace;
uniform mat4 uModel;
void main() {
    gl_Position = uLightSpace * uModel * vec4(aPos, 1.0);
}
)";

const char* SHADOW_FS = R"(
#version 330 core
void main() {}
)";

const char* SCENE_VS = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTex;

out vec3 vFragPos;
out vec3 vNormal;
out vec2 vTex;
out vec4 vLightSpacePos;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProj;
uniform mat4 uLightSpace;
uniform vec2 uTexScale;
uniform vec2 uTexOffset;

void main() {
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vFragPos = worldPos.xyz;
    vNormal = normalize(mat3(transpose(inverse(uModel))) * aNormal);
    vTex = aTex * uTexScale + uTexOffset;
    vLightSpacePos = uLightSpace * worldPos;
    gl_Position = uProj * uView * worldPos;
}
)";

const char* SCENE_FS = R"(
#version 330 core
in vec3 vFragPos;
in vec3 vNormal;
in vec2 vTex;
in vec4 vLightSpacePos;

out vec4 FragColor;

uniform sampler2D uDiffuseTex;
uniform sampler2D uShadowMap;
uniform int uUseTexture;
uniform vec3 uColorTint;
uniform float uAlpha;
uniform float uSpecularStr;
uniform float uShininess;
uniform vec3 uEmissive;

uniform vec3 uViewPos;
uniform vec3 uDirLightDir;
uniform vec3 uDirLightColor;
uniform vec3 uAmbientColor;
uniform vec3 uFogColor;
uniform float uFogDensity;
uniform float uShadowStrength;

#define MAX_PLIGHTS 16
uniform int uNumPLights;
uniform vec3 uPLightPos[MAX_PLIGHTS];
uniform vec3 uPLightColor[MAX_PLIGHTS];
uniform float uPLightRadius[MAX_PLIGHTS];

float calcShadow(vec4 lightSpacePos, vec3 N, vec3 L) {
    vec3 proj = lightSpacePos.xyz / lightSpacePos.w;
    proj = proj * 0.5 + 0.5;
    if (proj.z > 1.0 || proj.x < 0.0 || proj.x > 1.0 || proj.y < 0.0 || proj.y > 1.0)
        return 0.0;
    float bias = max(0.0025 * (1.0 - dot(N, L)), 0.0006);
    float shadow = 0.0;
    vec2 texelSize = 1.0 / vec2(textureSize(uShadowMap, 0));
    for (int x = -1; x <= 1; ++x) {
        for (int y = -1; y <= 1; ++y) {
            float pcfDepth = texture(uShadowMap, proj.xy + vec2(x, y) * texelSize).r;
            shadow += (proj.z - bias > pcfDepth) ? 1.0 : 0.0;
        }
    }
    return (shadow / 9.0) * uShadowStrength;
}

void main() {
    vec4 texCol = (uUseTexture == 1) ? texture(uDiffuseTex, vTex) : vec4(1.0);
    vec3 albedo = texCol.rgb * uColorTint;
    vec3 N = normalize(vNormal);
    vec3 V = normalize(uViewPos - vFragPos);

    // Directional Sun/Moon Blinn-Phong
    vec3 L = normalize(-uDirLightDir);
    float diff = max(dot(N, L), 0.0);
    vec3 H = normalize(L + V);
    float spec = pow(max(dot(N, H), 0.0), uShininess) * uSpecularStr;

    float shadow = calcShadow(vLightSpacePos, N, L);
    vec3 lighting = uAmbientColor * albedo + (1.0 - shadow) * uDirLightColor * (diff * albedo + spec);

    // Dynamic Point Lights (Carnival Bulbs, Lamp Posts, Firework Flashes)
    for (int i = 0; i < uNumPLights; ++i) {
        vec3 toL = uPLightPos[i] - vFragPos;
        float dist = length(toL);
        if (dist < uPLightRadius[i]) {
            vec3 pL = toL / max(dist, 0.001);
            float att = 1.0 - (dist / uPLightRadius[i]);
            att = att * att;
            float pDiff = max(dot(N, pL), 0.0);
            vec3 pH = normalize(pL + V);
            float pSpec = pow(max(dot(N, pH), 0.0), uShininess) * uSpecularStr;
            lighting += att * uPLightColor[i] * (pDiff * albedo + pSpec);
        }
    }

    lighting += uEmissive;

    // Distance atmospheric fog
    float viewDist = length(uViewPos - vFragPos);
    float fogFactor = exp(-pow(viewDist * uFogDensity, 2.0));
    fogFactor = clamp(fogFactor, 0.0, 1.0);
    vec3 finalRGB = mix(uFogColor, lighting, fogFactor);

    FragColor = vec4(finalRGB, uAlpha * texCol.a);
}
)";

const char* SKY_VS = R"(
#version 330 core
layout (location = 0) in vec2 aPos;
out vec2 vUV;
void main() {
    vUV = aPos * 0.5 + 0.5;
    gl_Position = vec4(aPos, 0.999, 1.0);
}
)";

const char* SKY_FS = R"(
#version 330 core
in vec2 vUV;
out vec4 FragColor;

uniform vec3 uSkyTop;
uniform vec3 uSkyHorizon;
uniform vec2 uCelestialUV;
uniform vec3 uCelestialColor;
uniform float uCelestialAlpha;
uniform float uIsMoon;
uniform float uTime;
uniform float uNightFactor;
uniform float uRainFactor;
uniform float uAspect;

float hash21(vec2 p) {
    p = fract(p * vec2(123.34, 456.21));
    p += dot(p, p + 45.32);
    return fract(p.x * p.y);
}

void main() {
    float h = clamp(vUV.y, 0.0, 1.0);
    vec3 col = mix(uSkyHorizon, uSkyTop, pow(h, 0.72));

    // Twinkling stars at night
    if (uNightFactor > 0.02 && h > 0.28) {
        vec2 grid = vUV * vec2(95.0, 52.0);
        vec2 id = floor(grid);
        vec2 gv = fract(grid) - 0.5;
        float rnd = hash21(id);
        if (rnd > 0.93) {
            float d = length(gv);
            float twinkle = 0.55 + 0.45 * sin(uTime * 3.0 + rnd * 60.0);
            float star = smoothstep(0.16, 0.01, d) * twinkle * smoothstep(0.28, 0.55, h);
            col += vec3(0.90, 0.94, 1.0) * star * uNightFactor * (1.0 - 0.75 * uRainFactor);
        }
    }

    // Sun or Moon disk + atmospheric glow
    if (uCelestialAlpha > 0.01) {
        vec2 diff = (vUV - uCelestialUV) * vec2(uAspect, 1.0);
        float d = length(diff);
        float halo = exp(-d * 10.0) * 0.42;
        float disk = smoothstep(0.052, 0.044, d);
        vec3 diskCol = uCelestialColor;
        if (uIsMoon > 0.5 && disk > 0.01) {
            float crater = smoothstep(0.016, 0.011, length(diff - vec2(0.014, 0.010))) * 0.16
                         + smoothstep(0.012, 0.008, length(diff - vec2(-0.015, -0.012))) * 0.14;
            diskCol *= (1.0 - crater);
        }
        col += uCelestialColor * halo * uCelestialAlpha;
        col = mix(col, diskCol, disk * uCelestialAlpha);
    }

    FragColor = vec4(col, 1.0);
}
)";

const char* PARTICLE_VS = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
layout (location = 2) in float aSize;

out vec4 vColor;
uniform mat4 uView;
uniform mat4 uProj;
uniform float uScreenH;

void main() {
    vColor = aColor;
    vec4 viewPos = uView * vec4(aPos, 1.0);
    gl_Position = uProj * viewPos;
    float dist = max(-viewPos.z, 0.5);
    gl_PointSize = clamp(aSize * uScreenH / dist, 1.5, 42.0);
}
)";

const char* PARTICLE_FS = R"(
#version 330 core
in vec4 vColor;
out vec4 FragColor;
uniform int uMode; // 0 = soft glow dot, 1 = water/rain streak

void main() {
    vec2 p = gl_PointCoord * 2.0 - 1.0;
    float r2 = dot(p, p);
    if (r2 > 1.0) discard;
    float alpha = (uMode == 0) ? pow(1.0 - r2, 1.8) : (1.0 - r2);
    FragColor = vec4(vColor.rgb, vColor.a * alpha);
}
)";

const char* LINE_VS = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec4 aColor;
out vec4 vColor;
uniform mat4 uView;
uniform mat4 uProj;
void main() {
    vColor = aColor;
    gl_Position = uProj * uView * vec4(aPos, 1.0);
}
)";

const char* LINE_FS = R"(
#version 330 core
in vec4 vColor;
out vec4 FragColor;
void main() {
    FragColor = vColor;
}
)";

const char* HUD_VS = R"(
#version 330 core
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aUV;
out vec2 vUV;
uniform vec4 uRect; // x, y, w, h in NDC
void main() {
    vUV = aUV;
    vec2 p = uRect.xy + aPos * uRect.zw;
    gl_Position = vec4(p, 0.0, 1.0);
}
)";

const char* HUD_FS = R"(
#version 330 core
in vec2 vUV;
out vec4 FragColor;
uniform sampler2D uTex;
uniform int uUseTex;
uniform vec4 uColor;
void main() {
    if (uUseTex == 1) {
        vec4 t = texture(uTex, vUV);
        FragColor = t * uColor;
    } else {
        FragColor = uColor;
    }
}
)";

// ============================================================================
// 3. MESH & SHADER HELPERS
// ============================================================================
struct Mesh {
    GLuint vao = 0, vbo = 0, ebo = 0;
    GLsizei indexCount = 0;
    void draw() const {
        glBindVertexArray(vao);
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
    }
};

struct Vertex {
    float px, py, pz;
    float nx, ny, nz;
    float u, v;
};

GLuint compileShader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, nullptr);
    glCompileShader(s);
    GLint ok = 0;
    glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetShaderInfoLog(s, sizeof(log), nullptr, log);
        std::printf("Shader compile error:\n%s\n", log);
    }
    return s;
}

GLuint createProgram(const char* vsSrc, const char* fsSrc) {
    GLuint vs = compileShader(GL_VERTEX_SHADER, vsSrc);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fsSrc);
    GLuint p = glCreateProgram();
    glAttachShader(p, vs);
    glAttachShader(p, fs);
    glLinkProgram(p);
    GLint ok = 0;
    glGetProgramiv(p, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024];
        glGetProgramInfoLog(p, sizeof(log), nullptr, log);
        std::printf("Program link error:\n%s\n", log);
    }
    glDeleteShader(vs);
    glDeleteShader(fs);
    return p;
}

Mesh uploadMesh(const std::vector<Vertex>& verts, const std::vector<unsigned int>& idx) {
    Mesh m;
    m.indexCount = static_cast<GLsizei>(idx.size());
    glGenVertexArrays(1, &m.vao);
    glGenBuffers(1, &m.vbo);
    glGenBuffers(1, &m.ebo);
    glBindVertexArray(m.vao);
    glBindBuffer(GL_ARRAY_BUFFER, m.vbo);
    glBufferData(GL_ARRAY_BUFFER, verts.size() * sizeof(Vertex), verts.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, idx.size() * sizeof(unsigned int), idx.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glBindVertexArray(0);
    return m;
}

Mesh buildBoxMesh() {
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    auto addFace = [&](Vec3 p0, Vec3 p1, Vec3 p2, Vec3 p3, Vec3 n) {
        unsigned int b = static_cast<unsigned int>(v.size());
        v.push_back({p0.x, p0.y, p0.z, n.x, n.y, n.z, 0.0f, 0.0f});
        v.push_back({p1.x, p1.y, p1.z, n.x, n.y, n.z, 1.0f, 0.0f});
        v.push_back({p2.x, p2.y, p2.z, n.x, n.y, n.z, 1.0f, 1.0f});
        v.push_back({p3.x, p3.y, p3.z, n.x, n.y, n.z, 0.0f, 1.0f});
        idx.insert(idx.end(), {b, b + 1, b + 2, b, b + 2, b + 3});
    };
    addFace({-0.5f, -0.5f,  0.5f}, { 0.5f, -0.5f,  0.5f}, { 0.5f,  0.5f,  0.5f}, {-0.5f,  0.5f,  0.5f}, { 0,  0,  1});
    addFace({ 0.5f, -0.5f, -0.5f}, {-0.5f, -0.5f, -0.5f}, {-0.5f,  0.5f, -0.5f}, { 0.5f,  0.5f, -0.5f}, { 0,  0, -1});
    addFace({-0.5f, -0.5f, -0.5f}, {-0.5f, -0.5f,  0.5f}, {-0.5f,  0.5f,  0.5f}, {-0.5f,  0.5f, -0.5f}, {-1,  0,  0});
    addFace({ 0.5f, -0.5f,  0.5f}, { 0.5f, -0.5f, -0.5f}, { 0.5f,  0.5f, -0.5f}, { 0.5f,  0.5f,  0.5f}, { 1,  0,  0});
    addFace({-0.5f,  0.5f,  0.5f}, { 0.5f,  0.5f,  0.5f}, { 0.5f,  0.5f, -0.5f}, {-0.5f,  0.5f, -0.5f}, { 0,  1,  0});
    addFace({-0.5f, -0.5f, -0.5f}, { 0.5f, -0.5f, -0.5f}, { 0.5f, -0.5f,  0.5f}, {-0.5f, -0.5f,  0.5f}, { 0, -1,  0});
    return uploadMesh(v, idx);
}

Mesh buildPlaneMesh(int gridN, float size) {
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    for (int z = 0; z <= gridN; ++z) {
        for (int x = 0; x <= gridN; ++x) {
            float fx = (static_cast<float>(x) / gridN - 0.5f) * size;
            float fz = (static_cast<float>(z) / gridN - 0.5f) * size;
            v.push_back({fx, 0.0f, fz, 0.0f, 1.0f, 0.0f, static_cast<float>(x) / gridN, static_cast<float>(z) / gridN});
        }
    }
    for (int z = 0; z < gridN; ++z) {
        for (int x = 0; x < gridN; ++x) {
            unsigned int i0 = z * (gridN + 1) + x;
            unsigned int i1 = i0 + 1;
            unsigned int i2 = i0 + (gridN + 1);
            unsigned int i3 = i2 + 1;
            idx.insert(idx.end(), {i0, i2, i1, i1, i2, i3});
        }
    }
    return uploadMesh(v, idx);
}

Mesh buildSphereMesh(int stacks, int slices) {
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    for (int i = 0; i <= stacks; ++i) {
        float phi = PI * i / stacks;
        for (int j = 0; j <= slices; ++j) {
            float theta = 2.0f * PI * j / slices;
            float x = std::sin(phi) * std::cos(theta);
            float y = std::cos(phi);
            float z = std::sin(phi) * std::sin(theta);
            v.push_back({0.5f * x, 0.5f * y, 0.5f * z, x, y, z, static_cast<float>(j) / slices, static_cast<float>(i) / stacks});
        }
    }
    for (int i = 0; i < stacks; ++i) {
        for (int j = 0; j < slices; ++j) {
            unsigned int a = i * (slices + 1) + j;
            unsigned int b = a + slices + 1;
            idx.insert(idx.end(), {a, b, a + 1, a + 1, b, b + 1});
        }
    }
    return uploadMesh(v, idx);
}

Mesh buildCylinderMesh(int slices, float topScale = 1.0f) {
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    // Side
    for (int i = 0; i <= 1; ++i) {
        float y = i - 0.5f;
        float r = (i == 0) ? 0.5f : 0.5f * topScale;
        for (int j = 0; j <= slices; ++j) {
            float a = 2.0f * PI * j / slices;
            float cx = std::cos(a), cz = std::sin(a);
            Vec3 n = normalize(Vec3(cx, 0.5f * (1.0f - topScale), cz));
            v.push_back({r * cx, y, r * cz, n.x, n.y, n.z, static_cast<float>(j) / slices, static_cast<float>(i)});
        }
    }
    for (int j = 0; j < slices; ++j) {
        unsigned int a = j;
        unsigned int b = a + slices + 1;
        idx.insert(idx.end(), {a, a + 1, b, a + 1, b + 1, b});
    }
    // Bottom & Top caps
    auto addCap = [&](float y, float r, float ny, bool flip) {
        if (r < 0.001f) return;
        unsigned int center = static_cast<unsigned int>(v.size());
        v.push_back({0.0f, y, 0.0f, 0.0f, ny, 0.0f, 0.5f, 0.5f});
        for (int j = 0; j <= slices; ++j) {
            float a = 2.0f * PI * j / slices;
            float cx = std::cos(a), cz = std::sin(a);
            v.push_back({r * cx, y, r * cz, 0.0f, ny, 0.0f, 0.5f + 0.5f * cx, 0.5f + 0.5f * cz});
        }
        for (int j = 0; j < slices; ++j) {
            if (flip) idx.insert(idx.end(), {center, center + 1 + j, center + 2 + j});
            else idx.insert(idx.end(), {center, center + 2 + j, center + 1 + j});
        }
    };
    addCap(-0.5f, 0.5f, -1.0f, true);
    addCap( 0.5f, 0.5f * topScale, 1.0f, false);
    return uploadMesh(v, idx);
}

Mesh buildTorusMesh(float majorR, float minorR, int majSegs, int minSegs) {
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    for (int i = 0; i <= majSegs; ++i) {
        float u = 2.0f * PI * i / majSegs;
        float cu = std::cos(u), su = std::sin(u);
        for (int j = 0; j <= minSegs; ++j) {
            float vv = 2.0f * PI * j / minSegs;
            float cv = std::cos(vv), sv = std::sin(vv);
            float x = (majorR + minorR * cv) * cu;
            float y = (majorR + minorR * cv) * su;
            float z = minorR * sv;
            Vec3 n = normalize(Vec3(cv * cu, cv * su, sv));
            v.push_back({x, y, z, n.x, n.y, n.z, static_cast<float>(i) / majSegs, static_cast<float>(j) / minSegs});
        }
    }
    for (int i = 0; i < majSegs; ++i) {
        for (int j = 0; j < minSegs; ++j) {
            unsigned int a = i * (minSegs + 1) + j;
            unsigned int b = a + minSegs + 1;
            idx.insert(idx.end(), {a, b, a + 1, a + 1, b, b + 1});
        }
    }
    return uploadMesh(v, idx);
}

Mesh buildPyramidMesh() {
    std::vector<Vertex> v;
    std::vector<unsigned int> idx;
    Vec3 apex(0.0f, 0.5f, 0.0f);
    Vec3 c[4] = {{-0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, 0.5f}, {0.5f, -0.5f, -0.5f}, {-0.5f, -0.5f, -0.5f}};
    for (int i = 0; i < 4; ++i) {
        Vec3 p1 = c[i], p2 = c[(i + 1) % 4];
        Vec3 n = normalize(cross(p2 - p1, apex - p1));
        unsigned int b = static_cast<unsigned int>(v.size());
        v.push_back({p1.x, p1.y, p1.z, n.x, n.y, n.z, 0.0f, 0.0f});
        v.push_back({p2.x, p2.y, p2.z, n.x, n.y, n.z, 1.0f, 0.0f});
        v.push_back({apex.x, apex.y, apex.z, n.x, n.y, n.z, 0.5f, 1.0f});
        idx.insert(idx.end(), {b, b + 1, b + 2});
    }
    unsigned int b = static_cast<unsigned int>(v.size());
    v.push_back({c[3].x, c[3].y, c[3].z, 0, -1, 0, 0, 0});
    v.push_back({c[2].x, c[2].y, c[2].z, 0, -1, 0, 1, 0});
    v.push_back({c[1].x, c[1].y, c[1].z, 0, -1, 0, 1, 1});
    v.push_back({c[0].x, c[0].y, c[0].z, 0, -1, 0, 0, 1});
    idx.insert(idx.end(), {b, b + 1, b + 2, b, b + 2, b + 3});
    return uploadMesh(v, idx);
}

// ============================================================================
// 4. PROCEDURAL TEXTURES & TINY 5x7 BITMAP FONT
// ============================================================================
struct Textures {
    GLuint grass = 0;
    GLuint stone = 0;
    GLuint wood = 0;
    GLuint stripeRed = 0;
    GLuint stripeTeal = 0;
    GLuint stripePurple = 0;
    GLuint brick = 0;
    GLuint water = 0;
    GLuint banner = 0;
    GLuint closedSign = 0;
    GLuint hudFont = 0;
} gTex;

GLuint createTextureRGBA(int w, int h, const std::vector<unsigned char>& pixels, bool repeat = true) {
    GLuint id = 0;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels.data());
    glGenerateMipmap(GL_TEXTURE_2D);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return id;
}

// Minimal 5x7 bitmap glyph table for ASCII 32..95 (uppercase + digits + punctuation)
static const unsigned char FONT_5X7[][5] = {
    {0x00,0x00,0x00,0x00,0x00}, // ' '
    {0x00,0x00,0x5F,0x00,0x00}, // '!'
    {0x00,0x07,0x00,0x07,0x00}, // '"'
    {0x14,0x7F,0x14,0x7F,0x14}, // '#'
    {0x24,0x2A,0x7F,0x2A,0x12}, // '$'
    {0x23,0x13,0x08,0x64,0x62}, // '%'
    {0x36,0x49,0x55,0x22,0x50}, // '&'
    {0x00,0x05,0x03,0x00,0x00}, // '''
    {0x00,0x1C,0x22,0x41,0x00}, // '('
    {0x00,0x41,0x22,0x1C,0x00}, // ')'
    {0x14,0x08,0x3E,0x08,0x14}, // '*'
    {0x08,0x08,0x3E,0x08,0x08}, // '+'
    {0x00,0x50,0x30,0x00,0x00}, // ','
    {0x08,0x08,0x08,0x08,0x08}, // '-'
    {0x00,0x60,0x60,0x00,0x00}, // '.'
    {0x20,0x10,0x08,0x04,0x02}, // '/'
    {0x3E,0x51,0x49,0x45,0x3E}, // '0'
    {0x00,0x42,0x7F,0x40,0x00}, // '1'
    {0x42,0x61,0x51,0x49,0x46}, // '2'
    {0x21,0x41,0x45,0x4B,0x31}, // '3'
    {0x18,0x14,0x12,0x7F,0x10}, // '4'
    {0x27,0x45,0x45,0x45,0x39}, // '5'
    {0x3C,0x4A,0x49,0x49,0x30}, // '6'
    {0x01,0x71,0x09,0x05,0x03}, // '7'
    {0x36,0x49,0x49,0x49,0x36}, // '8'
    {0x06,0x49,0x49,0x29,0x1E}, // '9'
    {0x00,0x36,0x36,0x00,0x00}, // ':'
    {0x00,0x56,0x36,0x00,0x00}, // ';'
    {0x08,0x14,0x22,0x41,0x00}, // '<'
    {0x14,0x14,0x14,0x14,0x14}, // '='
    {0x00,0x41,0x22,0x14,0x08}, // '>'
    {0x02,0x01,0x51,0x09,0x06}, // '?'
    {0x32,0x49,0x79,0x41,0x3E}, // '@'
    {0x7E,0x11,0x11,0x11,0x7E}, // 'A'
    {0x7F,0x49,0x49,0x49,0x36}, // 'B'
    {0x3E,0x41,0x41,0x41,0x22}, // 'C'
    {0x7F,0x41,0x41,0x22,0x1C}, // 'D'
    {0x7F,0x49,0x49,0x49,0x41}, // 'E'
    {0x7F,0x09,0x09,0x09,0x01}, // 'F'
    {0x3E,0x41,0x49,0x49,0x7A}, // 'G'
    {0x7F,0x08,0x08,0x08,0x7F}, // 'H'
    {0x00,0x41,0x7F,0x41,0x00}, // 'I'
    {0x20,0x40,0x41,0x3F,0x01}, // 'J'
    {0x7F,0x08,0x14,0x22,0x41}, // 'K'
    {0x7F,0x40,0x40,0x40,0x40}, // 'L'
    {0x7F,0x02,0x0C,0x02,0x7F}, // 'M'
    {0x7F,0x04,0x08,0x10,0x7F}, // 'N'
    {0x3E,0x41,0x41,0x41,0x3E}, // 'O'
    {0x7F,0x09,0x09,0x09,0x06}, // 'P'
    {0x3E,0x41,0x51,0x21,0x5E}, // 'Q'
    {0x7F,0x09,0x19,0x29,0x46}, // 'R'
    {0x46,0x49,0x49,0x49,0x31}, // 'S'
    {0x01,0x01,0x7F,0x01,0x01}, // 'T'
    {0x3F,0x40,0x40,0x40,0x3F}, // 'U'
    {0x1F,0x20,0x40,0x20,0x1F}, // 'V'
    {0x3F,0x40,0x38,0x40,0x3F}, // 'W'
    {0x63,0x14,0x08,0x14,0x63}, // 'X'
    {0x07,0x08,0x70,0x08,0x07}, // 'Y'
    {0x61,0x51,0x49,0x45,0x43}, // 'Z'
    {0x00,0x7F,0x41,0x41,0x00}, // '['
    {0x02,0x04,0x08,0x10,0x20}, // '\'
    {0x00,0x41,0x41,0x7F,0x00}, // ']'
    {0x04,0x02,0x01,0x02,0x04}, // '^'
    {0x40,0x40,0x40,0x40,0x40}, // '_'
};

void drawTextToBuffer(std::vector<unsigned char>& buf, int bw, int bh,
                      const char* txt, int startX, int startY, int scale,
                      unsigned char r, unsigned char g, unsigned char b) {
    int cx = startX;
    for (int k = 0; txt[k] != '\0'; ++k) {
        char ch = txt[k];
        if (ch >= 'a' && ch <= 'z') ch = ch - 'a' + 'A';
        int idx = ch - 32;
        if (idx < 0 || idx >= 64) idx = 0;
        for (int col = 0; col < 5; ++col) {
            unsigned char bits = FONT_5X7[idx][col];
            for (int row = 0; row < 7; ++row) {
                if (bits & (1 << row)) {
                    for (int sy = 0; sy < scale; ++sy) {
                        for (int sx = 0; sx < scale; ++sx) {
                            int px = cx + col * scale + sx;
                            int py = startY + (6 - row) * scale + sy;
                            if (px >= 0 && px < bw && py >= 0 && py < bh) {
                                int p = (py * bw + px) * 4;
                                buf[p] = r; buf[p + 1] = g; buf[p + 2] = b; buf[p + 3] = 255;
                            }
                        }
                    }
                }
            }
        }
        cx += 6 * scale;
    }
}

void initTextures() {
    const int S = 128;
    std::vector<unsigned char> buf(S * S * 4);

    // 1. Grass texture
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int n = ((x * 73 + y * 137) ^ (x * y)) & 31;
            int p = (y * S + x) * 4;
            buf[p]     = static_cast<unsigned char>(78 + n);
            buf[p + 1] = static_cast<unsigned char>(146 + (n * 3) / 2);
            buf[p + 2] = static_cast<unsigned char>(54 + n / 2);
            buf[p + 3] = 255;
        }
    }
    gTex.grass = createTextureRGBA(S, S, buf);

    // 2. Cobblestone / fairground plaza texture
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int row = y / 16;
            int ox = (row % 2) * 16;
            int bx = (x + ox) % 32;
            int by = y % 16;
            bool mortar = (bx < 2 || by < 2);
            int n = ((x * 41 + y * 97) ^ (row * 19)) & 23;
            int p = (y * S + x) * 4;
            if (mortar) {
                buf[p] = 165; buf[p + 1] = 132; buf[p + 2] = 94;
            } else {
                buf[p]     = static_cast<unsigned char>(205 + n);
                buf[p + 1] = static_cast<unsigned char>(168 + n);
                buf[p + 2] = static_cast<unsigned char>(120 + n / 2);
            }
            buf[p + 3] = 255;
        }
    }
    gTex.stone = createTextureRGBA(S, S, buf);

    // 3. Wood grain texture
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            float gVal = std::sin(x * 0.35f + std::sin(y * 0.12f) * 1.8f) * 14.0f;
            bool plank = (x % 32 == 0);
            int p = (y * S + x) * 4;
            if (plank) {
                buf[p] = 74; buf[p + 1] = 44; buf[p + 2] = 24;
            } else {
                buf[p]     = static_cast<unsigned char>(clampf(138.0f + gVal, 80.0f, 180.0f));
                buf[p + 1] = static_cast<unsigned char>(clampf(86.0f + gVal * 0.7f, 45.0f, 120.0f));
                buf[p + 2] = static_cast<unsigned char>(clampf(48.0f + gVal * 0.4f, 25.0f, 75.0f));
            }
            buf[p + 3] = 255;
        }
    }
    gTex.wood = createTextureRGBA(S, S, buf);

    // 4. Striped awning textures
    auto makeStripe = [&](unsigned char r1, unsigned char g1, unsigned char b1,
                          unsigned char r2, unsigned char g2, unsigned char b2) {
        for (int y = 0; y < S; ++y) {
            for (int x = 0; x < S; ++x) {
                bool first = ((x / 16) % 2) == 0;
                int shade = (y % 4 == 0) ? -6 : 0;
                int p = (y * S + x) * 4;
                buf[p]     = static_cast<unsigned char>(clampf((first ? r1 : r2) + shade, 0, 255));
                buf[p + 1] = static_cast<unsigned char>(clampf((first ? g1 : g2) + shade, 0, 255));
                buf[p + 2] = static_cast<unsigned char>(clampf((first ? b1 : b2) + shade, 0, 255));
                buf[p + 3] = 255;
            }
        }
        return createTextureRGBA(S, S, buf);
    };
    gTex.stripeRed    = makeStripe(204, 40, 36, 248, 240, 224);
    gTex.stripeTeal   = makeStripe(24, 142, 136, 250, 242, 220);
    gTex.stripePurple = makeStripe(142, 32, 186, 250, 248, 240);

    // 5. Cottage brick/plaster texture
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            int n = ((x * 59 + y * 83) & 15) - 8;
            int p = (y * S + x) * 4;
            buf[p]     = static_cast<unsigned char>(clampf(242 + n, 0, 255));
            buf[p + 1] = static_cast<unsigned char>(clampf(220 + n, 0, 255));
            buf[p + 2] = static_cast<unsigned char>(clampf(178 + n, 0, 255));
            buf[p + 3] = 255;
        }
    }
    gTex.brick = createTextureRGBA(S, S, buf);

    // 6. Animated water ripple texture
    for (int y = 0; y < S; ++y) {
        for (int x = 0; x < S; ++x) {
            float wave = std::sin(x * 0.20f + std::cos(y * 0.25f) * 2.0f) * 18.0f
                       + std::cos(y * 0.30f - x * 0.10f) * 12.0f;
            int p = (y * S + x) * 4;
            buf[p]     = static_cast<unsigned char>(clampf(52.0f + wave, 20.0f, 140.0f));
            buf[p + 1] = static_cast<unsigned char>(clampf(148.0f + wave, 90.0f, 215.0f));
            buf[p + 2] = static_cast<unsigned char>(clampf(208.0f + wave, 150.0f, 255.0f));
            buf[p + 3] = 225;
        }
    }
    gTex.water = createTextureRGBA(S, S, buf);

    // 7. Entry Gate Banner Texture ("VILLAGE CARNIVAL - ENTRY GATE")
    const int BW = 768, BH = 128;
    std::vector<unsigned char> bbuf(BW * BH * 4);
    for (int y = 0; y < BH; ++y) {
        for (int x = 0; x < BW; ++x) {
            bool border = (x < 10 || x >= BW - 10 || y < 10 || y >= BH - 10);
            int p = (y * BW + x) * 4;
            if (border) {
                bbuf[p] = 166; bbuf[p + 1] = 104; bbuf[p + 2] = 44;
            } else {
                bbuf[p] = 255; bbuf[p + 1] = 228; bbuf[p + 2] = 164;
            }
            bbuf[p + 3] = 255;
        }
    }
    drawTextToBuffer(bbuf, BW, BH, "VILLAGE CARNIVAL - ENTRY GATE", 123, 53, 3, 142, 24, 24);
    gTex.banner = createTextureRGBA(BW, BH, bbuf, false);

    // 8. Closed Shop Sign Texture
    const int CW = 256, CH = 96;
    std::vector<unsigned char> cbuf(CW * CH * 4);
    for (int y = 0; y < CH; ++y) {
        for (int x = 0; x < CW; ++x) {
            bool border = (x < 6 || x >= CW - 6 || y < 6 || y >= CH - 6);
            int p = (y * CW + x) * 4;
            if (border) {
                cbuf[p] = 230; cbuf[p + 1] = 190; cbuf[p + 2] = 80;
            } else {
                cbuf[p] = 140; cbuf[p + 1] = 28; cbuf[p + 2] = 28;
            }
            cbuf[p + 3] = 255;
        }
    }
    drawTextToBuffer(cbuf, CW, CH, "CLOSED", 34, 28, 5, 250, 242, 230);
    gTex.closedSign = createTextureRGBA(CW, CH, cbuf, false);

    // 9. HUD Font Atlas Texture (16x4 grid of 8x8 cells = 128x32)
    const int FW = 128, FH = 32;
    std::vector<unsigned char> fbuf(FW * FH * 4, 0);
    for (int c = 0; c < 64; ++c) {
        int gx = (c % 16) * 8 + 1;
        int gy = (c / 16) * 8 + 1;
        for (int col = 0; col < 5; ++col) {
            unsigned char bits = FONT_5X7[c][col];
            for (int row = 0; row < 7; ++row) {
                if (bits & (1 << row)) {
                    int px = gx + col;
                    int py = gy + (6 - row);
                    int p = (py * FW + px) * 4;
                    fbuf[p] = 255; fbuf[p + 1] = 255; fbuf[p + 2] = 255; fbuf[p + 3] = 255;
                }
            }
        }
    }
    glGenTextures(1, &gTex.hudFont);
    glBindTexture(GL_TEXTURE_2D, gTex.hudFont);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, FW, FH, 0, GL_RGBA, GL_UNSIGNED_BYTE, fbuf.data());
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

// ============================================================================
// 5. SCENE STATE, PARTICLES, BIRDS, CLOUDS, CAMERA & RESOURCES
// ============================================================================
struct Cloud {
    float x, y, z, scale, speed;
};

struct Bird {
    float x, y, z, speed, wingPhase;
};

struct WaterParticle {
    Vec3 pos, vel;
    float life, maxLife;
    bool active;
};

struct FireworkParticle {
    Vec3 pos, vel, color;
    float life, maxLife;
    bool isRocket;
};

struct PointLight {
    Vec3 pos, color;
    float radius;
};

int gWidth = 1280, gHeight = 720;
bool gIsNight = false;
bool gIsRaining = false;
float gNight = 0.0f;
float gRain = 0.0f;
float gTime = 0.0f;

float gWheelAngle = 0.0f;
int gWheelSpeed = 1; // -3 to +3

float gHumanX[3] = {-3.0f, 1.4f, 4.4f};
float gHumanDir[3] = {1.0f, -1.0f, 1.0f};
float gWalkPhase = 0.0f;

// Camera System
int gCamPreset = 0;
Vec3 gCamPos(0.0f, 4.6f, 16.5f);
float gCamYaw = -90.0f;
float gCamPitch = -11.0f;
float gCamFov = 48.0f;
bool gMouseDrag = false;
int gLastMouseX = 0, gLastMouseY = 0;
bool gKeyDown[256] = {};

// Dynamic entities
std::vector<Cloud> gClouds;
std::vector<Bird> gBirds;
std::vector<WaterParticle> gWaterParticles;
std::vector<FireworkParticle> gFireworks;
std::vector<Vec3> gRainDrops;
Vec3 gFlashPos(0, 8, -4), gFlashColor(0, 0, 0);
float gFlashStrength = 0.0f;

// GL Objects
GLuint gShadowProg = 0, gSceneProg = 0, gSkyProg = 0, gParticleProg = 0, gLineProg = 0, gHudProg = 0;
GLuint gShadowFBO = 0, gShadowTex = 0;
const int SHADOW_SIZE = 4096;

Mesh gBox, gPlane, gSphere, gCyl, gCone, gTorus, gPyramid;
GLuint gSkyVAO = 0, gSkyVBO = 0;
GLuint gPartVAO = 0, gPartVBO = 0;
GLuint gLineVAO = 0, gLineVBO = 0;
GLuint gHudVAO = 0, gHudVBO = 0;

void initEntities() {
    gClouds = {
        {-16.0f, 11.5f, -18.0f, 1.4f, 0.38f},
        { -4.0f, 12.8f, -22.0f, 1.7f, 0.28f},
        {  8.5f, 10.6f, -16.0f, 1.3f, 0.44f},
        { 18.0f, 12.2f, -24.0f, 1.5f, 0.32f}
    };
    gBirds = {
        {-10.0f, 7.6f, -7.0f, 1.6f, 0.0f},
        {-10.7f, 7.9f, -7.5f, 1.6f, 1.1f},
        {-11.3f, 7.4f, -6.6f, 1.6f, 2.2f},
        {  4.0f, 8.8f, -11.0f, 1.3f, 0.7f},
        {  3.3f, 9.1f, -11.4f, 1.3f, 1.9f}
    };
    gWaterParticles.resize(260);
    for (size_t i = 0; i < gWaterParticles.size(); ++i) {
        gWaterParticles[i].active = false;
        gWaterParticles[i].life = static_cast<float>(i % 60) * 0.03f;
        gWaterParticles[i].maxLife = 1.6f;
    }
    gRainDrops.resize(1500);
    for (auto& r : gRainDrops) {
        r = Vec3(randf(-28.0f, 28.0f), randf(0.0f, 15.0f), randf(-16.0f, 30.0f));
    }
}

void spawnFireworkRocket() {
    static const Vec3 palette[] = {
        {1.0f, 0.28f, 0.28f}, {1.0f, 0.85f, 0.22f}, {0.25f, 0.92f, 0.55f},
        {0.30f, 0.72f, 1.0f}, {0.95f, 0.36f, 0.95f}, {1.0f, 0.58f, 0.20f}
    };
    FireworkParticle rk;
    rk.pos = Vec3(randf(-6.5f, 6.5f), 0.3f, randf(-9.5f, -5.0f));
    rk.vel = Vec3(randf(-0.9f, 0.9f), randf(7.6f, 9.4f), randf(-0.5f, 0.5f));
    rk.color = palette[std::rand() % 6];
    rk.life = 0.0f;
    rk.maxLife = randf(0.72f, 0.92f);
    rk.isRocket = true;
    gFireworks.push_back(rk);
}

void explodeFirework(const Vec3& origin, const Vec3& baseColor) {
    gFlashPos = origin;
    gFlashColor = baseColor;
    gFlashStrength = 1.0f;

    Vec3 secColor(1.0f, 0.95f, 0.68f);
    int count = 140;
    for (int i = 0; i < count; ++i) {
        float theta = randf(0.0f, 2.0f * PI);
        float phi = std::acos(randf(-1.0f, 1.0f));
        float spd = randf(2.4f, 5.6f);
        FireworkParticle p;
        p.pos = origin;
        p.vel = Vec3(
            spd * std::sin(phi) * std::cos(theta),
            spd * std::cos(phi),
            spd * std::sin(phi) * std::sin(theta)
        );
        p.color = (i % 3 == 0) ? secColor : baseColor;
        p.life = 0.0f;
        p.maxLife = randf(1.3f, 2.0f);
        p.isRocket = false;
        gFireworks.push_back(p);
    }
}

void setCameraPreset(int preset) {
    gCamPreset = preset % 8;
    if (gCamPreset == 0) { // Grand Overview
        gCamPos = Vec3(0.0f, 4.6f, 16.5f); gCamYaw = -90.0f; gCamPitch = -11.0f; gCamFov = 48.0f;
    } else if (gCamPreset == 1) { // Fountain & Entrance Gate Plaza
        gCamPos = Vec3(-3.6f, 2.5f, 10.6f); gCamYaw = -62.0f; gCamPitch = -7.0f; gCamFov = 48.0f;
    } else if (gCamPreset == 2) { // Ferris Wheel Close-up
        gCamPos = Vec3(2.8f, 3.6f, 6.8f); gCamYaw = -54.0f; gCamPitch = 5.0f; gCamFov = 50.0f;
    } else if (gCamPreset == 3) { // Elevated Aerial Panorama
        gCamPos = Vec3(-10.5f, 9.2f, 13.5f); gCamYaw = -55.0f; gCamPitch = -24.0f; gCamFov = 50.0f;
    } else {
        const Vec3 p[4] = {{0,6,7}, {-3,7,6}, {3,7,6}, {0,24,36}};
        const float yw[4] = {90, 180, 0, -90}, pt[4] = {-14, -18, -18, -36};
        int k = gCamPreset - 4;
        gCamPos = p[k]; gCamYaw = yw[k]; gCamPitch = pt[k]; gCamFov = 55.0f;
    }
}

Vec3 getCamForward() {
    float yr = gCamYaw * PI / 180.0f;
    float pr = gCamPitch * PI / 180.0f;
    return normalize(Vec3(std::cos(yr) * std::cos(pr), std::sin(pr), std::sin(yr) * std::cos(pr)));
}

// ============================================================================
// 6. SCENE RENDERING HELPERS (Shadow Pass + Lit Pass)
// ============================================================================
struct DrawContext {
    bool depthOnly = false;
    GLuint prog = 0;
    GLint locModel = -1, locUseTex = -1, locTexScale = -1, locTexOffset = -1;
    GLint locTint = -1, locAlpha = -1, locSpec = -1, locShin = -1, locEmis = -1;

    void bindMaterial(GLuint tex, Vec3 tint, float sx = 1.0f, float sy = 1.0f,
                      float spec = 0.25f, float shin = 24.0f,
                      Vec3 emis = Vec3(0, 0, 0), float alpha = 1.0f,
                      float ox = 0.0f, float oy = 0.0f) const {
        if (depthOnly) return;
        glUniform1i(locUseTex, tex != 0 ? 1 : 0);
        if (tex != 0) {
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, tex);
        }
        glUniform2f(locTexScale, sx, sy);
        glUniform2f(locTexOffset, ox, oy);
        glUniform3f(locTint, tint.x, tint.y, tint.z);
        glUniform1f(locAlpha, alpha);
        glUniform1f(locSpec, spec);
        glUniform1f(locShin, shin);
        glUniform3f(locEmis, emis.x, emis.y, emis.z);
    }

    void drawMesh(const Mesh& m, const Mat4& model) const {
        glUniformMatrix4fv(locModel, 1, GL_FALSE, model.m);
        m.draw();
    }
};

Mesh buildGableMesh() {   // triangular prism: ridge along X
    std::vector<Vertex> v; std::vector<unsigned int> idx;
    auto tri = [&](Vec3 a, Vec3 b, Vec3 c) {
        Vec3 n = normalize(cross(b - a, c - a));
        unsigned int k = static_cast<unsigned int>(v.size());
        v.push_back({a.x,a.y,a.z,n.x,n.y,n.z,0,0}); v.push_back({b.x,b.y,b.z,n.x,n.y,n.z,1,0});
        v.push_back({c.x,c.y,c.z,n.x,n.y,n.z,0.5f,1});
        idx.insert(idx.end(), {k, k + 1, k + 2});
    };
    Vec3 a(-0.5f,0,0.5f), b(0.5f,0,0.5f), c(0.5f,0,-0.5f), d(-0.5f,0,-0.5f), e(-0.5f,1,0), g(0.5f,1,0);
    tri(a,b,g); tri(a,g,e); tri(c,d,e); tri(c,e,g); tri(b,c,g); tri(d,a,e);
    return uploadMesh(v, idx);
}

void drawCottage3D(const DrawContext& dc, Vec3 pos, float yaw, Vec3 roofColor) {
    static Mesh gable = buildGableMesh();
    Mat4 base = Mat4::translate(pos.x, pos.y, pos.z) * Mat4::rotateY(yaw);
    auto put = [&](const Mesh& m, Vec3 p, Vec3 sz, Vec3 col, GLuint tex = 0, float tx = 1, float ty = 1, Vec3 em = Vec3()) {
        dc.bindMaterial(tex, col, tx, ty, 0.15f, 16.0f, em);
        dc.drawMesh(m, base * Mat4::translate(p.x, p.y, p.z) * Mat4::scale(sz.x, sz.y, sz.z));
    };
    put(gBox, {0,0.15f,0}, {3.0f,0.3f,2.4f}, {0.75f,0.72f,0.7f}, gTex.stone, 3, 0.5f);   // plinth
    put(gBox, {0,1.3f,0}, {2.8f,2.0f,2.2f}, {1,1,1}, gTex.brick, 2, 1.5f);                // walls
    put(gable, {0,2.3f,0}, {2.8f,1.1f,2.2f}, {1,1,1}, gTex.brick, 2, 1);                  // gable ends
    for (int s = -1; s <= 1; s += 2) {   // two tiled roof slopes with overhang
        dc.bindMaterial(gTex.wood, roofColor, 5, 2, 0.2f, 16.0f);
        dc.drawMesh(gBox, base * Mat4::translate(0, 2.87f, s * 0.64f) * Mat4::rotateX(s * 0.785f) * Mat4::scale(3.2f, 0.12f, 1.8f));
    }
    put(gBox, {0,3.5f,0}, {3.25f,0.12f,0.18f}, roofColor * 0.6f);                         // ridge
    put(gBox, {0.8f,3.4f,-0.45f}, {0.32f,0.9f,0.32f}, {0.62f,0.32f,0.24f});               // chimney
    put(gBox, {0.8f,3.9f,-0.45f}, {0.42f,0.1f,0.42f}, {0.3f,0.3f,0.3f});
    put(gBox, {-0.45f,0.98f,1.12f}, {0.78f,1.4f,0.06f}, {0.95f,0.93f,0.88f});             // door frame
    put(gBox, {-0.45f,0.95f,1.15f}, {0.62f,1.3f,0.05f}, {0.55f,0.34f,0.2f}, gTex.wood);
    put(gSphere, {-0.24f,0.95f,1.2f}, {0.08f,0.08f,0.08f}, {0.9f,0.75f,0.3f});            // knob
    put(gBox, {-0.45f,0.12f,1.4f}, {0.9f,0.18f,0.4f}, {0.6f,0.58f,0.55f});                // step
    put(gBox, {-0.45f,1.82f,1.33f}, {1.1f,0.08f,0.5f}, roofColor);                        // porch roof
    Vec3 glass = lerp3(Vec3(0.45f,0.65f,0.85f), Vec3(1.0f,0.85f,0.42f), gNight), lit = Vec3(1.0f,0.75f,0.3f) * gNight;
    const Vec3 win[4] = {{0.65f,1.4f,1.11f}, {1.41f,1.4f,0}, {-1.41f,1.4f,0}, {0.65f,1.4f,-1.11f}};
    for (int i = 0; i < 4; ++i) {
        bool side = (i == 1 || i == 2);
        Vec3 p = win[i];
        put(gBox, p, side ? Vec3(0.05f,0.82f,0.82f) : Vec3(0.82f,0.82f,0.05f), {0.95f,0.93f,0.88f});
        put(gBox, p, side ? Vec3(0.08f,0.66f,0.66f) : Vec3(0.66f,0.66f,0.08f), glass, 0, 1, 1, lit);
        put(gBox, p, side ? Vec3(0.11f,0.05f,0.66f) : Vec3(0.05f,0.66f,0.11f), {0.95f,0.93f,0.88f});
        put(gBox, p, side ? Vec3(0.11f,0.66f,0.05f) : Vec3(0.66f,0.05f,0.11f), {0.95f,0.93f,0.88f});
        put(gBox, {p.x,p.y - 0.46f,p.z}, side ? Vec3(0.18f,0.08f,0.95f) : Vec3(0.95f,0.08f,0.18f), {0.5f,0.3f,0.2f});
    }
}

void drawTree3D(const DrawContext& dc, Vec3 pos, float scale) {
    Mat4 base = Mat4::translate(pos.x, pos.y, pos.z) * Mat4::scale(scale, scale, scale);
    dc.bindMaterial(gTex.wood, Vec3(0.75f, 0.58f, 0.42f), 1.0f, 2.0f, 0.1f, 8.0f);
    dc.drawMesh(gCyl, base * Mat4::translate(0.0f, 0.85f, 0.0f) * Mat4::scale(0.28f, 1.7f, 0.28f));

    dc.bindMaterial(gTex.grass, Vec3(0.72f, 0.96f, 0.68f), 2.0f, 2.0f, 0.12f, 12.0f);
    dc.drawMesh(gSphere, base * Mat4::translate(0.0f, 2.1f, 0.0f) * Mat4::scale(1.65f, 1.45f, 1.65f));
    dc.drawMesh(gSphere, base * Mat4::translate(-0.55f, 1.85f, 0.35f) * Mat4::scale(1.1f, 1.0f, 1.1f));
    dc.drawMesh(gSphere, base * Mat4::translate( 0.55f, 1.85f, -0.3f) * Mat4::scale(1.1f, 1.0f, 1.1f));
}

void drawStall3D(const DrawContext& dc, Vec3 pos, float yaw, GLuint roofTex,
                 Vec3 shirtColor, int goodsType, const Vec3 bulbColors[6], float blinkPhase) {
    Mat4 base = Mat4::translate(pos.x, pos.y, pos.z) * Mat4::rotateY(yaw);

    // Wood Platform & Counter
    dc.bindMaterial(gTex.wood, Vec3(0.86f, 0.72f, 0.58f), 2.0f, 1.0f, 0.2f, 16.0f);
    dc.drawMesh(gBox, base * Mat4::translate(0.0f, 0.08f, 0.0f) * Mat4::scale(3.4f, 0.16f, 2.2f));
    dc.drawMesh(gBox, base * Mat4::translate(0.0f, 0.55f, 0.78f) * Mat4::scale(3.1f, 0.90f, 0.42f));
    dc.bindMaterial(gTex.wood, Vec3(1.05f, 0.88f, 0.72f), 2.0f, 1.0f, 0.3f, 24.0f);
    dc.drawMesh(gBox, base * Mat4::translate(0.0f, 1.02f, 0.80f) * Mat4::scale(3.3f, 0.12f, 0.65f));

    // Back wall & side pillars
    dc.bindMaterial(gTex.wood, Vec3(0.95f, 0.82f, 0.65f), 2.0f, 2.0f, 0.15f, 12.0f);
    dc.drawMesh(gBox, base * Mat4::translate(0.0f, 1.35f, -0.88f) * Mat4::scale(3.1f, 2.5f, 0.14f));
    dc.drawMesh(gBox, base * Mat4::translate(-1.52f, 1.35f,  0.80f) * Mat4::scale(0.18f, 2.5f, 0.18f));
    dc.drawMesh(gBox, base * Mat4::translate( 1.52f, 1.35f,  0.80f) * Mat4::scale(0.18f, 2.5f, 0.18f));
    dc.drawMesh(gBox, base * Mat4::translate(-1.52f, 1.35f, -0.82f) * Mat4::scale(0.18f, 2.5f, 0.18f));
    dc.drawMesh(gBox, base * Mat4::translate( 1.52f, 1.35f, -0.82f) * Mat4::scale(0.18f, 2.5f, 0.18f));

    // Striped Canopy Roof
    dc.bindMaterial(roofTex, Vec3(1.0f, 1.0f, 1.0f), 2.5f, 1.0f, 0.25f, 24.0f);
    dc.drawMesh(gPyramid, base * Mat4::translate(0.0f, 3.05f, 0.0f) * Mat4::rotateY(PI * 0.25f) * Mat4::scale(3.05f, 1.15f, 2.35f));

    // Fascia board for bulbs
    dc.bindMaterial(gTex.wood, Vec3(0.55f, 0.36f, 0.24f), 2.0f, 1.0f, 0.2f, 16.0f);
    dc.drawMesh(gBox, base * Mat4::translate(0.0f, 2.48f, 1.04f) * Mat4::scale(3.45f, 0.18f, 0.14f));

    // Colorful Blinking Bulbs Above Stall (different colors per stall!)
    for (int i = 0; i < 6; ++i) {
        float bx = -1.25f + i * 0.50f;
        float blink = 0.5f + 0.5f * std::sin(gTime * 5.2f + blinkPhase + i * 1.05f);
        float glow = (0.35f + 0.85f * gNight) * (0.25f + 0.95f * blink);
        Vec3 c = bulbColors[i];
        dc.bindMaterial(0, c * 0.8f + Vec3(0.2f, 0.2f, 0.2f), 1, 1, 0.9f, 64.0f, c * glow * 1.4f);
        dc.drawMesh(gSphere, base * Mat4::translate(bx, 2.46f, 1.14f) * Mat4::scale(0.14f, 0.14f, 0.14f));
    }

    // Shopkeeper inside (visible during day before shutter closes)
    if (gNight < 0.85f) {
        dc.bindMaterial(0, Vec3(0.94f, 0.74f, 0.56f), 1, 1, 0.2f, 16.0f);
        dc.drawMesh(gSphere, base * Mat4::translate(0.0f, 1.62f, 0.08f) * Mat4::scale(0.32f, 0.35f, 0.32f));
        dc.bindMaterial(0, Vec3(0.12f, 0.10f, 0.09f), 1, 1, 0.2f, 16.0f);
        dc.drawMesh(gSphere, base * Mat4::translate(0.0f, 1.70f, 0.05f) * Mat4::scale(0.33f, 0.24f, 0.33f));
        dc.bindMaterial(0, shirtColor, 1, 1, 0.2f, 16.0f);
        dc.drawMesh(gBox, base * Mat4::translate(0.0f, 1.24f, 0.08f) * Mat4::scale(0.42f, 0.45f, 0.24f));
    }

    // Goods on Counter
    for (int g = -1; g <= 1; ++g) {
        float gx = g * 0.72f;
        if (goodsType == 0) { // Clay pots
            dc.bindMaterial(0, Vec3(0.72f, 0.35f, 0.18f), 1, 1, 0.35f, 24.0f);
            dc.drawMesh(gSphere, base * Mat4::translate(gx, 1.24f, 0.82f) * Mat4::scale(0.32f, 0.34f, 0.32f));
            dc.drawMesh(gCyl,    base * Mat4::translate(gx, 1.42f, 0.82f) * Mat4::scale(0.14f, 0.10f, 0.14f));
        } else if (goodsType == 1) { // Sweet jars
            Vec3 jc = (g == -1) ? Vec3(0.92f, 0.28f, 0.28f) : (g == 0 ? Vec3(0.96f, 0.78f, 0.18f) : Vec3(0.24f, 0.68f, 0.90f));
            dc.bindMaterial(0, jc, 1, 1, 0.7f, 48.0f);
            dc.drawMesh(gCyl, base * Mat4::translate(gx, 1.24f, 0.82f) * Mat4::scale(0.26f, 0.32f, 0.26f));
            dc.bindMaterial(0, Vec3(0.35f, 0.22f, 0.14f), 1, 1, 0.3f, 16.0f);
            dc.drawMesh(gCyl, base * Mat4::translate(gx, 1.42f, 0.82f) * Mat4::scale(0.22f, 0.06f, 0.22f));
        } else { // Pinwheels
            dc.bindMaterial(0, Vec3(0.88f, 0.74f, 0.28f), 1, 1, 0.2f, 16.0f);
            dc.drawMesh(gCyl, base * Mat4::translate(gx, 1.34f, 0.82f) * Mat4::scale(0.04f, 0.56f, 0.04f));
            Mat4 pw = base * Mat4::translate(gx, 1.60f, 0.85f) * Mat4::rotateZ(gTime * 1.8f + g);
            dc.bindMaterial(0, Vec3(0.98f, 0.82f, 0.12f), 1, 1, 0.4f, 32.0f);
            dc.drawMesh(gBox, pw * Mat4::scale(0.34f, 0.08f, 0.03f));
            dc.bindMaterial(0, Vec3(0.90f, 0.20f, 0.26f), 1, 1, 0.4f, 32.0f);
            dc.drawMesh(gBox, pw * Mat4::scale(0.08f, 0.34f, 0.03f));
        }
    }

    // Animated Roll-Down Metal Shutter at Night (No shop open at night!)
    if (gNight > 0.02f) {
        float shH = 1.48f * gNight;
        float shCenterY = 2.48f - shH * 0.5f;
        dc.bindMaterial(0, Vec3(0.36f, 0.39f, 0.44f), 1, 1, 0.5f, 32.0f);
        dc.drawMesh(gBox, base * Mat4::translate(0.0f, shCenterY, 0.96f) * Mat4::scale(2.96f, shH, 0.08f));

        if (gNight > 0.60f) {
            dc.bindMaterial(gTex.closedSign, Vec3(1.0f, 1.0f, 1.0f), 1, 1, 0.3f, 24.0f, Vec3(0.25f, 0.05f, 0.05f) * gNight);
            dc.drawMesh(gBox, base * Mat4::translate(0.0f, 1.75f, 1.02f) * Mat4::scale(1.15f, 0.42f, 0.04f));
        }
    }
}

void drawEntryGate3D(const DrawContext& dc) {
    Mat4 base = Mat4::translate(0.0f, 0.0f, 1.2f);
    // Stone Bases
    dc.bindMaterial(gTex.stone, Vec3(0.82f, 0.78f, 0.74f), 1.5f, 1.5f, 0.15f, 12.0f);
    dc.drawMesh(gBox, base * Mat4::translate(-2.45f, 0.25f, 0.0f) * Mat4::scale(0.75f, 0.50f, 0.75f));
    dc.drawMesh(gBox, base * Mat4::translate( 2.45f, 0.25f, 0.0f) * Mat4::scale(0.75f, 0.50f, 0.75f));

    // Tall Timber Pillars
    dc.bindMaterial(gTex.wood, Vec3(0.95f, 0.80f, 0.64f), 1.0f, 3.0f, 0.2f, 16.0f);
    dc.drawMesh(gCyl, base * Mat4::translate(-2.45f, 2.25f, 0.0f) * Mat4::scale(0.46f, 3.7f, 0.46f));
    dc.drawMesh(gCyl, base * Mat4::translate( 2.45f, 2.25f, 0.0f) * Mat4::scale(0.46f, 3.7f, 0.46f));

    // Finial Caps
    dc.bindMaterial(0, Vec3(0.86f, 0.64f, 0.24f), 1, 1, 0.6f, 32.0f);
    dc.drawMesh(gSphere, base * Mat4::translate(-2.45f, 4.22f, 0.0f) * Mat4::scale(0.55f, 0.55f, 0.55f));
    dc.drawMesh(gSphere, base * Mat4::translate( 2.45f, 4.22f, 0.0f) * Mat4::scale(0.55f, 0.55f, 0.55f));

    // Crossbeam + Textured Banner Sign
    dc.bindMaterial(gTex.wood, Vec3(0.85f, 0.68f, 0.52f), 3.0f, 1.0f, 0.2f, 16.0f);
    dc.drawMesh(gBox, base * Mat4::translate(0.0f, 3.85f, 0.0f) * Mat4::scale(5.4f, 0.24f, 0.28f));

    dc.bindMaterial(gTex.banner, Vec3(1.0f, 1.0f, 1.0f), 1.0f, 1.0f, 0.2f, 16.0f, Vec3(0.18f, 0.14f, 0.08f) * gNight);
    dc.drawMesh(gBox, base * Mat4::translate(0.0f, 3.22f, 0.02f) * Mat4::scale(4.4f, 0.92f, 0.14f));

    // Decorative Blinking Lights Around the Entrance Gate (Arch + Pillars)
    static const Vec3 archColors[4] = {
        {1.0f, 0.25f, 0.25f}, {1.0f, 0.88f, 0.20f}, {0.25f, 0.92f, 0.45f}, {0.28f, 0.72f, 1.0f}
    };
    for (int i = 0; i < 11; ++i) {
        float bx = -2.25f + i * 0.45f;
        float by = 3.98f + 0.30f * std::sin(PI * i / 10.0f);
        float blink = 0.5f + 0.5f * std::sin(gTime * 4.8f + i * 0.7f);
        float glow = (0.35f + 0.95f * gNight) * (0.30f + 0.90f * blink);
        Vec3 c = archColors[i % 4];
        dc.bindMaterial(0, c * 0.8f + Vec3(0.2f, 0.2f, 0.2f), 1, 1, 0.9f, 64.0f, c * glow * 1.5f);
        dc.drawMesh(gSphere, base * Mat4::translate(bx, by, 0.18f) * Mat4::scale(0.15f, 0.15f, 0.15f));
    }
    // Pillar vertical string bulbs
    for (int side = -1; side <= 1; side += 2) {
        for (int p = 0; p < 4; ++p) {
            float py = 1.2f + p * 0.75f;
            float blink = 0.5f + 0.5f * std::sin(gTime * 5.5f + p * 1.2f + (side > 0 ? 1.5f : 0.0f));
            float glow = (0.35f + 0.95f * gNight) * (0.35f + 0.85f * blink);
            Vec3 c = archColors[(p + (side > 0 ? 1 : 0)) % 4];
            dc.bindMaterial(0, c, 1, 1, 0.9f, 64.0f, c * glow * 1.4f);
            dc.drawMesh(gSphere, base * Mat4::translate(side * 2.45f, py, 0.26f) * Mat4::scale(0.13f, 0.13f, 0.13f));
        }
    }
}

void drawFerrisWheel3D(const DrawContext& dc) {
    Vec3 center(7.4f, 4.4f, -3.5f);
    float radius = 3.4f;
    Mat4 base = Mat4::translate(center.x, 0.0f, center.z);

    // Concrete Fairground Base
    dc.bindMaterial(gTex.stone, Vec3(0.80f, 0.76f, 0.72f), 2.5f, 1.5f, 0.2f, 16.0f);
    dc.drawMesh(gBox, base * Mat4::translate(0.0f, 0.15f, 0.0f) * Mat4::scale(4.6f, 0.30f, 3.0f));

    // Four A-Frame Support Legs (front & back pairs)
    dc.bindMaterial(0, Vec3(0.48f, 0.30f, 0.18f), 1, 1, 0.45f, 32.0f);
    for (int zSide = -1; zSide <= 1; zSide += 2) {
        float zOff = zSide * 0.85f;
        for (int xSide = -1; xSide <= 1; xSide += 2) {
            float tilt = xSide * 0.42f;
            Mat4 leg = base * Mat4::translate(xSide * 0.95f, 2.3f, zOff) * Mat4::rotateZ(tilt) * Mat4::scale(0.24f, 4.75f, 0.24f);
            dc.drawMesh(gBox, leg);
        }
        // Horizontal cross brace
        dc.drawMesh(gBox, base * Mat4::translate(0.0f, 1.6f, zOff) * Mat4::scale(2.6f, 0.18f, 0.18f));
    }

    // Main Axle
    dc.bindMaterial(0, Vec3(0.84f, 0.62f, 0.24f), 1, 1, 0.8f, 48.0f);
    dc.drawMesh(gCyl, Mat4::translate(center.x, center.y, center.z) * Mat4::rotateX(PI * 0.5f) * Mat4::scale(0.55f, 2.2f, 0.55f));

    // Rotating Double Rims + Spokes + Hub
    Mat4 wheelRot = Mat4::translate(center.x, center.y, center.z) * Mat4::rotateZ(gWheelAngle);
    for (int zSide = -1; zSide <= 1; zSide += 2) {
        float zOff = zSide * 0.52f;
        dc.bindMaterial(0, Vec3(0.56f, 0.36f, 0.20f), 1, 1, 0.55f, 32.0f);
        dc.drawMesh(gTorus, wheelRot * Mat4::translate(0.0f, 0.0f, zOff) * Mat4::scale(radius, radius, 1.0f));
        dc.bindMaterial(0, Vec3(0.75f, 0.54f, 0.28f), 1, 1, 0.55f, 32.0f);
        dc.drawMesh(gTorus, wheelRot * Mat4::translate(0.0f, 0.0f, zOff) * Mat4::scale(radius * 0.62f, radius * 0.62f, 1.0f));

        // 8 Radial Spokes
        for (int k = 0; k < 8; ++k) {
            float a = k * PI / 4.0f;
            Mat4 sp = wheelRot * Mat4::translate(0.0f, 0.0f, zOff) * Mat4::rotateZ(a) * Mat4::translate(radius * 0.5f, 0.0f, 0.0f) * Mat4::scale(radius, 0.09f, 0.09f);
            dc.drawMesh(gBox, sp);
        }
    }

    // 8 Upright Hanging Gondola Cabins
    for (int k = 0; k < 8; ++k) {
        float a = gWheelAngle + k * PI / 4.0f;
        Vec3 pinPos(center.x + radius * std::cos(a), center.y + radius * std::sin(a), center.z);
        Mat4 cab = Mat4::translate(pinPos.x, pinPos.y, pinPos.z);

        // Crossbar & Hanger Rods
        dc.bindMaterial(0, Vec3(0.35f, 0.24f, 0.15f), 1, 1, 0.4f, 24.0f);
        dc.drawMesh(gCyl, cab * Mat4::rotateX(PI * 0.5f) * Mat4::scale(0.10f, 1.15f, 0.10f));
        dc.drawMesh(gCyl, cab * Mat4::translate(-0.24f, -0.26f, 0.0f) * Mat4::scale(0.05f, 0.52f, 0.05f));
        dc.drawMesh(gCyl, cab * Mat4::translate( 0.24f, -0.26f, 0.0f) * Mat4::scale(0.05f, 0.52f, 0.05f));

        // Gondola Roof
        Vec3 roofCol = (k % 2 == 0) ? Vec3(0.20f, 0.54f, 0.78f) : Vec3(0.86f, 0.30f, 0.26f);
        dc.bindMaterial(0, roofCol, 1, 1, 0.4f, 24.0f);
        dc.drawMesh(gPyramid, cab * Mat4::translate(0.0f, -0.18f, 0.0f) * Mat4::rotateY(PI * 0.25f) * Mat4::scale(0.75f, 0.34f, 0.75f));

        // Gondola Basket (with warm lantern glow at night)
        Vec3 lantern = Vec3(1.0f, 0.85f, 0.42f) * (gNight * 0.65f);
        dc.bindMaterial(0, Vec3(0.95f, 0.75f, 0.32f), 1, 1, 0.35f, 24.0f, lantern);
        dc.drawMesh(gBox, cab * Mat4::translate(0.0f, -0.62f, 0.0f) * Mat4::scale(0.56f, 0.42f, 0.54f));
    }
}

void drawFountain3D(const DrawContext& dc, Vec3 pos) {
    Mat4 base = Mat4::translate(pos.x, pos.y, pos.z);

    // Outer Circular Stone Pool Wall & Floor
    dc.bindMaterial(gTex.stone, Vec3(0.85f, 0.82f, 0.78f), 4.0f, 1.0f, 0.25f, 24.0f);
    dc.drawMesh(gCyl, base * Mat4::translate(0.0f, 0.08f, 0.0f) * Mat4::scale(3.6f, 0.16f, 3.6f));
    dc.drawMesh(gTorus, base * Mat4::translate(0.0f, 0.32f, 0.0f) * Mat4::rotateX(PI * 0.5f) * Mat4::scale(1.80f, 1.80f, 1.0f));

    // Animated Circular Water Surface inside Pool
    dc.bindMaterial(gTex.water, Vec3(0.90f, 0.96f, 1.0f), 2.5f, 2.5f, 0.90f, 64.0f,
                    Vec3(0.08f, 0.24f, 0.36f) * gNight, 0.88f, gTime * 0.15f, -gTime * 0.12f);
    dc.drawMesh(gCyl, base * Mat4::translate(0.0f, 0.26f, 0.0f) * Mat4::scale(3.38f, 0.06f, 3.38f));

    // Central Tiered Stone Pedestal & Upper Basin
    dc.bindMaterial(gTex.stone, Vec3(0.90f, 0.88f, 0.84f), 2.0f, 1.5f, 0.3f, 24.0f);
    dc.drawMesh(gCyl, base * Mat4::translate(0.0f, 0.55f, 0.0f) * Mat4::scale(0.65f, 0.85f, 0.65f));
    dc.drawMesh(gCyl, base * Mat4::translate(0.0f, 0.98f, 0.0f) * Mat4::scale(1.45f, 0.16f, 1.45f));
    dc.drawMesh(gCyl, base * Mat4::translate(0.0f, 1.28f, 0.0f) * Mat4::scale(0.32f, 0.55f, 0.32f));
    dc.drawMesh(gSphere, base * Mat4::translate(0.0f, 1.60f, 0.0f) * Mat4::scale(0.34f, 0.34f, 0.34f));
}

void drawVisitor3D(const DrawContext& dc, Vec3 pos, float dirX, float scale,
                   Vec3 shirtCol, int style, float phase, float face = 100.0f) {
    float yaw = (face < 50.0f) ? face : (dirX >= 0.0f ? PI * 0.5f : -PI * 0.5f);
    bool kid = scale < 0.8f;
    bool coat = (style == 2 && gRain > 0.15f);
    bool umbrella = (style != 2 && gRain > 0.10f);
    float walk = std::sin(phase);
    Vec3 skin(0.80f,0.57f,0.41f), hair(0.09f,0.06f,0.05f), pants(0.17f,0.2f,0.3f), shoe(0.12f,0.09f,0.08f);
    Vec3 top = coat ? Vec3(0.98f,0.76f,0.08f) : shirtCol;
    Mat4 base = Mat4::translate(pos.x, pos.y + 0.025f * std::fabs(walk), pos.z)
              * Mat4::scale(scale, scale, scale) * Mat4::rotateY(yaw);
    auto put = [&](const Mesh& m, const Mat4& j, Vec3 p, Vec3 sz, Vec3 col) {
        dc.bindMaterial(0, col, 1, 1, 0.12f, 12.0f);
        dc.drawMesh(m, j * Mat4::translate(p.x, p.y, p.z) * Mat4::scale(sz.x, sz.y, sz.z));
    };
    for (int s = -1; s <= 1; s += 2) {   // legs with bending knees
        float sw = s * walk * 0.45f;
        Mat4 hip = base * Mat4::translate(s * 0.095f, 0.82f, 0) * Mat4::rotateX(sw);
        Mat4 knee = hip * Mat4::translate(0, -0.38f, 0) * Mat4::rotateX(std::max(0.0f, -s * std::cos(phase)) * 0.6f);
        put(gCyl, hip, {0,-0.19f,0}, {0.15f,0.4f,0.15f}, pants);
        put(gSphere, knee, {0,0,0}, {0.13f,0.13f,0.13f}, pants);
        put(gCyl, knee, {0,-0.19f,0}, {0.11f,0.38f,0.11f}, style == 1 ? skin : pants);
        put(gSphere, knee, {0,-0.39f,0.05f}, {0.14f,0.11f,0.27f}, shoe);
    }
    if (style == 1) {   // long dress with border
        put(gCone, base, {0,0.72f,0}, {0.52f,0.95f,0.42f}, shirtCol);
        put(gTorus, base * Mat4::translate(0,0.3f,0) * Mat4::rotateX(PI * 0.5f), {0,0,0}, {0.21f,0.17f,1}, {0.96f,0.78f,0.18f});
    } else {
        put(gSphere, base, {0,0.83f,0}, {0.32f,0.2f,0.22f}, pants);
    }
    put(gCyl, base, {0,1.07f,0}, {0.31f,0.46f,0.21f}, top);            // torso
    put(gSphere, base, {0,1.29f,0}, {0.42f,0.18f,0.23f}, top);          // shoulders
    put(gCyl, base, {0,1.39f,0}, {0.09f,0.1f,0.09f}, skin);             // neck
    Mat4 head = base * Mat4::translate(0, 1.56f, 0) * (kid ? Mat4::scale(1.18f,1.18f,1.18f) : Mat4::identity());
    put(gSphere, head, {0,0,0}, {0.25f,0.3f,0.26f}, skin);
    put(gSphere, head, {0,0.06f,-0.025f}, {0.28f,0.23f,0.28f}, hair);
    for (int s = -1; s <= 1; s += 2) {
        put(gSphere, head, {s * 0.048f,0.0f,0.122f}, {0.035f,0.025f,0.02f}, hair);   // eyes
        put(gSphere, head, {s * 0.127f,-0.01f,0}, {0.035f,0.07f,0.05f}, skin);       // ears
    }
    put(gSphere, head, {0,-0.04f,0.13f}, {0.035f,0.05f,0.045f}, skin);               // nose
    put(gBox, head, {0,-0.088f,0.112f}, {0.07f,0.014f,0.015f}, {0.6f,0.25f,0.22f});  // mouth
    if (style == 1) put(gSphere, head, {0,0.0f,-0.14f}, {0.17f,0.2f,0.15f}, hair);   // bun
    if (coat) put(gSphere, head, {0,0.05f,-0.05f}, {0.34f,0.34f,0.32f}, top);        // hood
    for (int s = -1; s <= 1; s += 2) {   // arms with elbows
        bool hold = (s > 0 && umbrella);
        Mat4 sh = base * Mat4::translate(s * 0.215f, 1.29f, 0) * Mat4::rotateX(hold ? -0.5f : -s * walk * 0.4f);
        Mat4 el = sh * Mat4::translate(0, -0.27f, 0) * Mat4::rotateX(hold ? -1.2f : -0.2f);
        put(gCyl, sh, {0,-0.13f,0}, {0.095f,0.28f,0.095f}, top);
        put(gSphere, el, {0,0,0}, {0.085f,0.085f,0.085f}, top);
        put(gCyl, el, {0,-0.12f,0}, {0.07f,0.25f,0.07f}, coat ? top : skin);
        put(gSphere, el, {0,-0.27f,0}, {0.075f,0.1f,0.075f}, skin);
    }
    if (umbrella) {
        float open = clampf((gRain - 0.1f) / 0.9f, 0.0f, 1.0f);
        put(gCyl, base, {0.22f,1.6f,0.25f}, {0.025f,0.9f,0.025f}, shoe);
        dc.bindMaterial(style == 1 ? gTex.stripeRed : gTex.stripePurple, {1,1,1}, 2, 1);
        dc.drawMesh(gCone, base * Mat4::translate(0.22f,2.1f,0.25f) * Mat4::scale(1.15f * open, 0.35f, 1.15f * open));
    }
}

// ---------------- EXTRA FAIRGROUND (all four sides) ----------------
float gRideAngle = 0.0f;
bool gRidesOn = true, gFireShow = false;
static const Vec3 kFun[6] = {{0.92f,0.22f,0.24f},{0.98f,0.80f,0.16f},{0.18f,0.70f,0.42f},
                             {0.20f,0.52f,0.95f},{0.86f,0.30f,0.82f},{0.98f,0.52f,0.14f}};

void part(const DrawContext& dc, const Mesh& m, const Mat4& base, Vec3 p, Vec3 sz, Vec3 col, float glow = 0.0f) {
    dc.bindMaterial(0, col, 1, 1, 0.3f, 24.0f, col * glow);
    dc.drawMesh(m, base * Mat4::translate(p.x, p.y, p.z) * Mat4::scale(sz.x, sz.y, sz.z));
}

void drawCarousel(const DrawContext& dc, Vec3 pos) {
    Mat4 b = Mat4::translate(pos.x, 0, pos.z);
    part(dc, gCyl, b, {0,0.2f,0}, {7,0.4f,7}, {0.75f,0.2f,0.25f});
    part(dc, gCyl, b, {0,2,0}, {0.5f,3.6f,0.5f}, {0.95f,0.8f,0.3f});
    dc.bindMaterial(gTex.stripeRed, {1,1,1}, 6, 1);
    dc.drawMesh(gCone, b * Mat4::translate(0,4.5f,0) * Mat4::scale(7.6f,1.7f,7.6f));
    part(dc, gSphere, b, {0,5.5f,0}, {0.5f,0.5f,0.5f}, kFun[1], gNight);
    for (int i = 0; i < 12; ++i) {
        float a = gRideAngle + i * PI / 6.0f;
        float up = 1.1f + 0.3f * std::sin(gRideAngle * 4.0f + i * PI * 0.5f);
        Mat4 h = b * Mat4::translate(2.7f * std::cos(a), up, 2.7f * std::sin(a)) * Mat4::rotateY(-a);
        part(dc, gCyl, h, {0,1.2f,0}, {0.07f,2.8f,0.07f}, {0.9f,0.75f,0.3f});
        part(dc, gBox, h, {0,0,0}, {0.3f,0.4f,0.9f}, kFun[i % 6]);          // horse body
        part(dc, gBox, h, {0,0.35f,0.5f}, {0.22f,0.5f,0.25f}, kFun[i % 6]); // neck + head
        if (i % 2 == 0) part(dc, gSphere, h, {0,0.55f,-0.05f}, {0.35f,0.45f,0.35f}, kFun[(i + 3) % 6]); // rider
        part(dc, gSphere, b, {3.6f * std::cos(i * PI / 6), 3.7f, 3.6f * std::sin(i * PI / 6)}, {0.18f,0.18f,0.18f}, kFun[i % 6], gNight);
    }
}

void drawSwingRide(const DrawContext& dc, Vec3 pos) {
    Mat4 b = Mat4::translate(pos.x, 0, pos.z);
    part(dc, gCyl, b, {0,0.2f,0}, {3,0.4f,3}, {0.5f,0.5f,0.55f});
    part(dc, gCyl, b, {0,3.2f,0}, {0.6f,6.0f,0.6f}, {0.2f,0.5f,0.9f});
    part(dc, gCyl, b, {0,6.2f,0}, {5,0.4f,5}, kFun[4]);
    part(dc, gCone, b, {0,7.0f,0}, {5,1.2f,5}, kFun[1]);
    float tilt = gRidesOn ? std::min(0.7f, 0.22f * std::abs(gWheelSpeed)) : 0.0f;
    for (int i = 0; i < 10; ++i) {
        Mat4 c = b * Mat4::translate(0,6.1f,0) * Mat4::rotateY(gRideAngle * 1.6f + i * PI / 5)
                   * Mat4::translate(2.3f,0,0) * Mat4::rotateZ(tilt);
        part(dc, gCyl, c, {0,-1.6f,0}, {0.04f,3.2f,0.04f}, {0.8f,0.8f,0.85f});
        part(dc, gBox, c, {0,-3.2f,0}, {0.45f,0.12f,0.45f}, kFun[i % 6]);
        part(dc, gBox, c, {0,-2.9f,0}, {0.25f,0.5f,0.25f}, kFun[(i + 2) % 6]);
        part(dc, gSphere, c, {0,-2.5f,0}, {0.28f,0.3f,0.28f}, {0.92f,0.71f,0.53f});
    }
}

void drawBumperCars(const DrawContext& dc, Vec3 pos) {
    Mat4 b = Mat4::translate(pos.x, 0, pos.z);
    part(dc, gBox, b, {0,0.08f,0}, {8,0.12f,7}, {0.22f,0.22f,0.27f});
    for (int s = -1; s <= 1; s += 2) {
        part(dc, gBox, b, {s * 4.0f,0.35f,0}, {0.2f,0.5f,7}, kFun[0]);
        part(dc, gBox, b, {0,0.35f,s * 3.5f}, {8,0.5f,0.2f}, kFun[1]);
    }
    for (int i = 0; i < 6; ++i) {  // separate lanes so cars never overlap
        float t = gRideAngle * (1.1f + 0.13f * i) + i * 1.7f;
        float x = 3.0f * std::sin(t), z = -2.6f + i * 1.04f;
        Mat4 c = b * Mat4::translate(x, 0.4f, z) * Mat4::rotateY(std::cos(t) >= 0 ? PI * 0.5f : -PI * 0.5f);
        part(dc, gBox, c, {0,0,0}, {0.7f,0.4f,1.0f}, kFun[i]);
        part(dc, gSphere, c, {0,0.55f,-0.1f}, {0.35f,0.4f,0.35f}, {0.92f,0.71f,0.53f});
        part(dc, gCyl, c, {0,0.8f,-0.45f}, {0.05f,1.4f,0.05f}, {0.7f,0.7f,0.7f});
    }
}

void drawTent(const DrawContext& dc, Vec3 pos, float s, GLuint tex) {
    Mat4 b = Mat4::translate(pos.x, 0, pos.z) * Mat4::scale(s, s, s);
    dc.bindMaterial(tex, {1,1,1}, 6, 1);
    dc.drawMesh(gCyl, b * Mat4::translate(0,1.2f,0) * Mat4::scale(5,2.4f,5));
    dc.drawMesh(gCone, b * Mat4::translate(0,3.6f,0) * Mat4::scale(5.8f,2.4f,5.8f));
    part(dc, gBox, b, {0,0.8f,2.5f}, {1.2f,1.6f,0.1f}, {0.15f,0.08f,0.1f});
    part(dc, gCyl, b, {0,5.2f,0}, {0.08f,0.9f,0.08f}, {0.8f,0.8f,0.8f});
    part(dc, gBox, b, {0.4f,5.45f,0}, {0.8f,0.4f,0.04f}, kFun[0]);
}

void drawStage(const DrawContext& dc, Vec3 pos) {
    Mat4 b = Mat4::translate(pos.x, 0, pos.z);
    part(dc, gBox, b, {0,0.4f,0}, {9,0.8f,4}, {0.5f,0.3f,0.18f});
    part(dc, gBox, b, {0,2.8f,1.9f}, {9,4,0.2f}, {0.55f,0.08f,0.16f});
    for (int s = -1; s <= 1; s += 2) part(dc, gCyl, b, {s * 4.3f,2.8f,-1.7f}, {0.25f,4,0.25f}, {0.9f,0.75f,0.3f});
    part(dc, gBox, b, {0,4.9f,-1.7f}, {9,0.3f,0.3f}, {0.9f,0.75f,0.3f});
    for (int i = 0; i < 9; ++i)
        part(dc, gSphere, b, {-4.0f + i,4.65f,-1.7f}, {0.22f,0.22f,0.22f}, kFun[i % 6], 0.3f + gNight * (0.6f + 0.4f * std::sin(gTime * 6 + i)));
    for (int i = -1; i <= 1; ++i)  // dancers
        drawVisitor3D(dc, Vec3(pos.x + i * 2.2f, 0.82f, pos.z), 1, 1.0f, kFun[i + 2], 1,
                      gTime * 6 + i, PI + 0.6f * std::sin(gTime * 2 + i));
}

void drawBalloonSeller(const DrawContext& dc, Vec3 pos) {
    drawVisitor3D(dc, pos, 1, 1.0f, kFun[5], 0, 0.0f, 0.0f);
    Mat4 b = Mat4::translate(pos.x, 0, pos.z);
    for (int i = 0; i < 7; ++i) {
        float x = 0.35f * std::cos(i * 0.9f) + 0.08f * std::sin(gTime * 2 + i), z = 0.35f * std::sin(i * 0.9f);
        part(dc, gCyl, b, {x * 0.5f,1.8f,z * 0.5f}, {0.015f,1.4f,0.015f}, {0.9f,0.9f,0.9f});
        part(dc, gSphere, b, {x,2.6f + 0.12f * (i % 3),z}, {0.42f,0.52f,0.42f}, kFun[i % 6], 0.25f * gNight);
    }
}

void drawCrowd(const DrawContext& dc) {
    // x1, z1, x2, z2 walking paths on every side
    static const float P[10][4] = {
        {-10,-1,-10,14}, {-21,6,-11,6}, {-21,-4,-11,-4}, {10.5f,-1,10.5f,14}, {11,5.5f,22,5.5f},
        {-12,13,12,13}, {-10,19.5f,10,19.5f}, {-22,17,-11,21}, {11,21,22,17}, {-20,-12.5f,20,-12.5f}};
    for (int i = 0; i < 40; ++i) {
        const float* p = P[i % 10];
        float dx = p[2] - p[0], dz = p[3] - p[1], len = std::sqrt(dx * dx + dz * dz);
        float u = std::fmod(gTime * (0.7f + 0.08f * (i % 5)) / len + i * 0.277f, 2.0f);
        float t = u < 1 ? u : 2 - u, dir = u < 1 ? 1.0f : -1.0f;
        bool kid = (i % 3 == 0);
        float side = 0.3f * ((i / 10) - 1.5f);
        drawVisitor3D(dc, Vec3(p[0] + dx * t - dz / len * side, 0.02f, p[1] + dz * t + dx / len * side), 1,
                      kid ? 0.68f : 0.98f, kFun[(i * 5) % 6], kid ? 2 : i % 2,
                      gTime * (kid ? 7.0f : 5.0f) + i, std::atan2(dx * dir, dz * dir));
    }
}

void drawTrain(const DrawContext& dc) {   // loops around the whole fair
    const Vec3 c[5] = {{-24,0,26.8f}, {24,0,26.8f}, {24,0,-9.5f}, {-24,0,-9.5f}, {-24,0,26.8f}};
    const float len[4] = {48.0f, 36.3f, 48.0f, 36.3f}, total = 168.6f;
    Mat4 id = Mat4::identity();
    for (int k = 0; k < 4; ++k) {   // rails and sleepers
        Vec3 d = normalize(c[k + 1] - c[k]), side(d.z, 0, -d.x), mid = (c[k] + c[k + 1]) * 0.5f;
        bool alongX = std::fabs(d.x) > 0.5f;
        for (int r = -1; r <= 1; r += 2) {
            Vec3 p = mid + side * (0.32f * r);
            part(dc, gBox, id, {p.x,0.1f,p.z}, {alongX ? len[k] : 0.08f, 0.08f, alongX ? 0.08f : len[k]}, {0.55f,0.57f,0.62f});
        }
        for (float u = 0.6f; u < len[k]; u += 1.3f) {
            Vec3 p = c[k] + d * u;
            part(dc, gBox, id, {p.x,0.05f,p.z}, {alongX ? 0.2f : 1.0f, 0.06f, alongX ? 1.0f : 0.2f}, {0.35f,0.22f,0.13f});
        }
    }
    for (int i = 0; i < 6; ++i) {   // engine + 5 wagons
        float u = std::fmod(gRideAngle * 5.0f - i * 1.7f, total);
        if (u < 0) u += total;
        int k = 0;
        while (k < 3 && u > len[k]) u -= len[k++];
        Vec3 d = normalize(c[k + 1] - c[k]), p = c[k] + d * u;
        Mat4 b = Mat4::translate(p.x, 0.15f, p.z) * Mat4::rotateY(std::atan2(d.x, d.z));
        for (int w = 0; w < 4; ++w)
            part(dc, gSphere, b, {(w % 2 ? 0.4f : -0.4f), 0.2f, (w / 2 ? 0.45f : -0.45f)}, {0.16f,0.4f,0.4f}, {0.1f,0.1f,0.12f});
        part(dc, gBox, b, {0,0.45f,0}, {0.85f,0.4f,1.4f}, kFun[i]);
        if (i == 0) {
            part(dc, gBox, b, {0,0.95f,-0.35f}, {0.8f,0.7f,0.6f}, kFun[3]);
            part(dc, gCyl, b, {0,0.95f,0.35f}, {0.25f,0.6f,0.25f}, {0.12f,0.12f,0.14f});
            part(dc, gSphere, b, {0,0.65f,0.72f}, {0.22f,0.22f,0.22f}, {1.0f,0.9f,0.5f}, gNight);
            for (int m = 0; m < 3; ++m) {   // smoke
                float t = std::fmod(gTime * 0.8f + m / 3.0f, 1.0f);
                part(dc, gSphere, b, {0,1.3f + t * 1.2f,0.35f - t * 0.6f}, {0.2f + t * 0.4f,0.2f + t * 0.3f,0.2f + t * 0.4f}, {0.85f,0.85f,0.88f});
            }
        } else {                            // two riding kids
            for (int r = -1; r <= 1; r += 2) {
                part(dc, gBox, b, {0,0.82f,r * 0.35f}, {0.3f,0.35f,0.22f}, kFun[(i + r + 2) % 6]);
                part(dc, gSphere, b, {0,1.15f,r * 0.35f}, {0.3f,0.32f,0.3f}, {0.92f,0.71f,0.53f});
            }
        }
    }
}

void drawPuppetShow(const DrawContext& dc, Vec3 pos) {   // faces -z
    Mat4 b = Mat4::translate(pos.x, 0, pos.z);
    part(dc, gBox, b, {0,0.7f,0}, {3.6f,1.4f,1.0f}, {0.55f,0.1f,0.18f});
    part(dc, gBox, b, {0,2.4f,0.45f}, {3.6f,2.0f,0.1f}, {0.12f,0.1f,0.3f});
    for (int s = -1; s <= 1; s += 2) part(dc, gBox, b, {s * 1.6f,2.4f,-0.3f}, {0.45f,2.0f,0.3f}, kFun[0]);
    part(dc, gPyramid, b, {0,4.0f,0}, {4.4f,1.2f,2.0f}, kFun[1]);
    for (int s = -1; s <= 1; s += 2) {   // two puppets on strings
        float t = gTime * 3.0f + s;
        Mat4 p = b * Mat4::translate(s * 0.65f + 0.2f * std::sin(t * 0.7f), 1.85f + 0.18f * std::fabs(std::sin(t)), -0.35f);
        Vec3 col = kFun[s + 3];
        part(dc, gCone, p, {0,0,0}, {0.55f,0.7f,0.4f}, col, 0.3f * gNight);
        part(dc, gSphere, p, {0,0.55f,0}, {0.4f,0.4f,0.4f}, {0.95f,0.75f,0.55f}, 0.3f * gNight);
        part(dc, gCone, p, {0,0.88f,0}, {0.35f,0.4f,0.35f}, kFun[s + 2]);
        for (int a = -1; a <= 1; a += 2) {
            Mat4 arm = p * Mat4::translate(a * 0.22f,0.2f,0) * Mat4::rotateZ(a * (0.9f + 0.6f * std::sin(t * 2 + a)));
            part(dc, gBox, arm, {a * 0.18f,0,0}, {0.36f,0.09f,0.09f}, col);
        }
        part(dc, gCyl, p, {0,1.3f,0}, {0.012f,0.8f,0.012f}, {0.9f,0.9f,0.9f});
    }
    for (int i = 0; i < 8; ++i)   // kids watching
        drawVisitor3D(dc, Vec3(pos.x - 1.8f + (i % 4) * 1.2f, 0.02f, pos.z - 2.2f - (i / 4) * 1.0f), 1,
                      0.62f, kFun[i % 6], 2, 0.0f, 0.0f);
}

void drawCar(const DrawContext& dc, Vec3 pos, float yaw, Vec3 paint, float roll) {   // front = +z
    Mat4 b = Mat4::translate(pos.x, pos.y, pos.z) * Mat4::rotateY(yaw);
    auto put = [&](const Mesh& m, Vec3 p, Vec3 sz, Vec3 col, float spec, float glow) {
        dc.bindMaterial(0, col, 1, 1, spec, 64.0f, col * glow);
        dc.drawMesh(m, b * Mat4::translate(p.x, p.y, p.z) * Mat4::scale(sz.x, sz.y, sz.z));
    };
    Vec3 glass(0.18f,0.28f,0.38f), black(0.05f,0.05f,0.06f);
    put(gBox, {0,0.55f,0}, {1.4f,0.42f,2.7f}, paint, 0.9f, 0);
    put(gSphere, {0,0.6f,1.2f}, {1.38f,0.38f,0.75f}, paint, 0.9f, 0);        // rounded nose
    put(gSphere, {0,0.6f,-1.2f}, {1.38f,0.38f,0.6f}, paint, 0.9f, 0);        // rounded tail
    put(gBox, {0,0.97f,-0.25f}, {1.24f,0.46f,1.25f}, glass, 1.0f, 0);        // windows
    put(gBox, {0,1.23f,-0.3f}, {1.28f,0.09f,1.1f}, paint, 0.9f, 0);          // roof
    for (int s = -1; s <= 1; s += 2) {
        dc.bindMaterial(0, glass, 1, 1, 1.0f, 64.0f);                          // slanted screens
        dc.drawMesh(gBox, b * Mat4::translate(0, 0.96f, -0.25f + s * 0.81f) * Mat4::rotateX(-s * 0.7f) * Mat4::scale(1.2f, 0.62f, 0.05f));
        put(gBox, {s * 0.63f,0.98f,-0.25f}, {0.03f,0.46f,0.08f}, paint, 0.9f, 0);        // pillar
        put(gBox, {s * 0.78f,0.85f,0.45f}, {0.18f,0.1f,0.08f}, paint, 0.9f, 0);          // mirror
        put(gSphere, {s * 0.45f,0.62f,1.53f}, {0.28f,0.16f,0.1f}, {1.0f,0.96f,0.75f}, 1.0f, 0.2f + gNight);
        put(gSphere, {s * 0.48f,0.62f,-1.48f}, {0.24f,0.14f,0.08f}, {0.95f,0.08f,0.05f}, 0.8f, 0.2f + 0.7f * gNight);
        for (int e = -1; e <= 1; e += 2) {   // tyres and alloy wheels
            Mat4 w = b * Mat4::translate(s * 0.7f, 0.33f, e * 0.88f) * Mat4::rotateX(roll);
            dc.bindMaterial(0, black, 1, 1, 0.1f, 8.0f);
            dc.drawMesh(gCyl, w * Mat4::rotateZ(PI * 0.5f) * Mat4::scale(0.64f, 0.24f, 0.64f));
            dc.bindMaterial(0, {0.75f,0.77f,0.8f}, 1, 1, 0.9f, 64.0f);
            dc.drawMesh(gCyl, w * Mat4::rotateZ(PI * 0.5f) * Mat4::scale(0.36f, 0.26f, 0.36f));
            dc.drawMesh(gBox, w * Mat4::translate(s * 0.13f, 0, 0) * Mat4::scale(0.02f, 0.5f, 0.07f));
        }
    }
    put(gBox, {0,0.5f,1.56f}, {0.5f,0.14f,0.04f}, black, 0.2f, 0);            // grille
    put(gBox, {0,0.5f,-1.51f}, {0.42f,0.12f,0.03f}, {0.95f,0.95f,0.9f}, 0.2f, 0); // number plate
}

void drawTownAndRoad(const DrawContext& dc) {
    Mat4 id = Mat4::identity();
    part(dc, gBox, id, {0,0.03f,32.2f}, {70,0.05f,3.6f}, {0.16f,0.16f,0.18f});
    for (int i = -17; i <= 17; ++i) part(dc, gBox, id, {i * 2.0f,0.065f,32.2f}, {1.0f,0.01f,0.1f}, {0.95f,0.9f,0.5f});
    for (int i = 0; i < 6; ++i) {   // driving cars, two lanes
        float dir = i < 3 ? 1.0f : -1.0f;
        float x = dir * (std::fmod(gTime * 5.0f + (i % 3) * 22.0f, 66.0f) - 33.0f);
        drawCar(dc, Vec3(x, 0, 32.2f - dir * 0.85f), dir * PI * 0.5f, kFun[i], gTime * 15.0f);
    }
    const Vec3 roofs[3] = {{0.84f,0.38f,0.26f}, {0.45f,0.5f,0.62f}, {0.68f,0.44f,0.26f}};
    for (int s = -1; s <= 1; s += 2) {
        part(dc, gBox, id, {s * 29.6f,0.025f,6}, {2.4f,0.04f,34}, {0.3f,0.3f,0.32f});   // parking strip
        for (int i = 0; i < 6; ++i) {
            drawCar(dc, Vec3(s * 29.6f, 0, -7.0f + i * 5.4f), i % 2 ? 0.0f : PI, kFun[(i + s + 3) % 6], 0);
            drawCottage3D(dc, Vec3(s * 33.2f, 0, -8.0f + i * 5.8f), -s * PI * 0.5f, roofs[i % 3]);
        }
    }
}

void drawExtraFair(const DrawContext& dc) {
    drawCarousel(dc, Vec3(-16, 0, 1));                 // left
    drawTent(dc, Vec3(-17, 0, 12), 1.2f, gTex.stripePurple);
    drawSwingRide(dc, Vec3(16, 0, 0));                 // right
    drawBumperCars(dc, Vec3(17, 0, 11));
    drawStage(dc, Vec3(0, 0, 24));                     // front
    drawTent(dc, Vec3(-19, 0, -12.5f), 0.9f, gTex.stripeTeal); // back
    drawTent(dc, Vec3(19, 0, -12.5f), 0.9f, gTex.stripeRed);
    const Vec3 st[4] = {{-7,0,17}, {7,0,17}, {-22,0,6}, {22,0,4}};
    const float yaw[4] = {PI, PI, PI * 0.5f, -PI * 0.5f};
    for (int i = 0; i < 4; ++i)
        drawStall3D(dc, st[i], yaw[i], i % 2 ? gTex.stripeTeal : gTex.stripeRed, kFun[i], i % 3, kFun, i * 1.3f);
    drawBalloonSeller(dc, Vec3(-3, 0, 15));
    drawBalloonSeller(dc, Vec3(11.5f, 0, 16));
    for (int s = -1; s <= 1; s += 2) {   // seesaws with kids, benches
        Mat4 b = Mat4::translate(s * 14.0f, 0, 20.0f);
        float a = 0.25f * std::sin(gTime * 2.0f + s);
        part(dc, gPyramid, b, {0,0.35f,0}, {0.6f,0.7f,0.6f}, kFun[3]);
        Mat4 pl = b * Mat4::translate(0,0.75f,0) * Mat4::rotateZ(a);
        part(dc, gBox, pl, {0,0,0}, {3.6f,0.12f,0.4f}, kFun[1]);
        for (int k = -1; k <= 1; k += 2) {
            part(dc, gBox, pl, {k * 1.6f,0.35f,0}, {0.3f,0.5f,0.25f}, kFun[k + 2]);
            part(dc, gSphere, pl, {k * 1.6f,0.75f,0}, {0.3f,0.32f,0.3f}, {0.92f,0.71f,0.53f});
        }
        Mat4 bench = Mat4::translate(s * 4.5f, 0, 15.0f);
        part(dc, gBox, bench, {0,0.45f,0}, {2,0.12f,0.6f}, {0.55f,0.35f,0.2f});
        part(dc, gBox, bench, {0,0.85f,0.3f}, {2,0.6f,0.1f}, {0.55f,0.35f,0.2f});
        part(dc, gBox, bench, {0,0.2f,0}, {1.7f,0.4f,0.4f}, {0.2f,0.2f,0.22f});
    }
    for (int i = 0; i <= 20; ++i) {      // boundary trees + bunting
        float z = -14.0f + i * 2.1f, x = -26.0f + i * 2.6f;
        if (i % 3 == 0) {
            drawTree3D(dc, Vec3(-27, 0, z), 1.2f); drawTree3D(dc, Vec3(27, 0, z), 1.2f);
            drawTree3D(dc, Vec3(x, 0, 30), 1.1f);
        }
        Mat4 id = Mat4::identity();
        const Vec3 q[3] = {{-25,0,z}, {25,0,z}, {x,0,28}};
        for (int k = 0; k < 3; ++k) {
            part(dc, gCyl, id, {q[k].x,1.5f,q[k].z}, {0.1f,3,0.1f}, {0.4f,0.26f,0.16f});
            part(dc, gPyramid, id, {q[k].x,3.2f,q[k].z}, {0.5f,0.5f,0.5f}, kFun[(i + k) % 6], 0.6f * gNight);
        }
    }
    drawTrain(dc);
    drawPuppetShow(dc, Vec3(-19, 0, 23.5f));
    drawTownAndRoad(dc);
    drawCrowd(dc);
}

void drawSceneGeometry(const DrawContext& dc) {
    // 1. Lush Village Meadow Ground
    dc.bindMaterial(gTex.grass, Vec3(0.94f, 1.0f, 0.90f), 28.0f, 28.0f, 0.05f, 8.0f);
    dc.drawMesh(gPlane, Mat4::translate(0.0f, 0.0f, -2.0f));

    // 2. Cobblestone Fairground Plaza & Promenade
    dc.bindMaterial(gTex.stone, Vec3(1.0f, 0.95f, 0.90f), 9.0f, 9.0f, 0.15f, 16.0f);
    dc.drawMesh(gBox, Mat4::translate(0.0f, 0.01f, 3.8f) * Mat4::scale(18.0f, 0.04f, 11.5f));
    dc.drawMesh(gBox, Mat4::translate(0.0f, 0.01f, -1.8f) * Mat4::scale(5.6f, 0.04f, 6.0f));

    // 3. Calm Winding Village River behind the fairground
    dc.bindMaterial(gTex.water, Vec3(0.92f, 0.98f, 1.0f), 8.0f, 1.5f, 0.85f, 64.0f,
                    Vec3(0.04f, 0.12f, 0.22f) * gNight, 0.90f, gTime * 0.06f, 0.0f);
    dc.drawMesh(gBox, Mat4::translate(0.0f, 0.015f, -7.8f) * Mat4::scale(48.0f, 0.03f, 2.8f));

    // 4. Rolling Background Hills
    dc.bindMaterial(gTex.grass, Vec3(0.62f, 0.82f, 0.56f), 6.0f, 3.0f, 0.05f, 8.0f);
    dc.drawMesh(gSphere, Mat4::translate(-13.0f, -0.6f, -15.5f) * Mat4::scale(14.0f, 6.5f, 8.0f));
    dc.drawMesh(gSphere, Mat4::translate( -2.0f, -0.8f, -17.0f) * Mat4::scale(16.0f, 7.6f, 9.0f));
    dc.drawMesh(gSphere, Mat4::translate( 11.0f, -0.6f, -15.5f) * Mat4::scale(15.0f, 6.8f, 8.5f));

    // 5. Village Cottages & Trees
    drawCottage3D(dc, Vec3(-8.5f, 0.0f, -11.2f), 0.25f, Vec3(0.84f, 0.38f, 0.26f));
    drawCottage3D(dc, Vec3(-3.8f, 0.0f, -11.8f), -0.15f, Vec3(0.68f, 0.44f, 0.26f));
    drawTree3D(dc, Vec3(-11.4f, 0.0f, -10.5f), 1.25f);
    drawTree3D(dc, Vec3( -6.1f, 0.0f, -11.2f), 1.05f);
    drawTree3D(dc, Vec3( -1.2f, 0.0f, -11.6f), 1.15f);
    drawTree3D(dc, Vec3(  3.2f, 0.0f, -11.2f), 1.20f);
    drawTree3D(dc, Vec3( 11.5f, 0.0f, -10.0f), 1.30f);

    // 6. Entry Gate & Decorative Blinking Lights
    drawEntryGate3D(dc);

    // 7. Animated Water Fountain near the Carnival Entrance
    drawFountain3D(dc, Vec3(0.0f, 0.02f, 5.2f));

    // 8. Three Different Colored Stalls with Blinking Bulbs & Night Shutters
    static const Vec3 stall1Bulbs[6] = {
        {1.0f, 0.85f, 0.15f}, {1.0f, 0.35f, 0.15f}, {1.0f, 0.92f, 0.35f},
        {1.0f, 0.45f, 0.15f}, {1.0f, 0.85f, 0.15f}, {1.0f, 0.30f, 0.20f}
    };
    static const Vec3 stall2Bulbs[6] = {
        {0.20f, 0.95f, 0.85f}, {0.95f, 0.30f, 0.85f}, {0.35f, 0.98f, 0.42f},
        {0.20f, 0.95f, 0.85f}, {0.95f, 0.30f, 0.85f}, {0.35f, 0.98f, 0.42f}
    };
    static const Vec3 stall3Bulbs[6] = {
        {0.78f, 0.32f, 1.0f}, {0.28f, 0.70f, 1.0f}, {1.0f, 0.90f, 0.22f},
        {0.78f, 0.32f, 1.0f}, {0.28f, 0.70f, 1.0f}, {1.0f, 0.90f, 0.22f}
    };
    drawStall3D(dc, Vec3(-6.2f, 0.02f, 0.8f),  0.22f, gTex.stripeRed,    Vec3(0.82f, 0.26f, 0.56f), 0, stall1Bulbs, 0.0f);
    drawStall3D(dc, Vec3( 5.8f, 0.02f, 0.8f), -0.22f, gTex.stripeTeal,   Vec3(0.18f, 0.62f, 0.38f), 1, stall2Bulbs, 1.7f);
    drawStall3D(dc, Vec3( 8.2f, 0.02f, 3.8f), -0.58f, gTex.stripePurple, Vec3(0.16f, 0.38f, 0.92f), 2, stall3Bulbs, 3.1f);

    // 9. Rotating 3D Ferris Wheel
    drawFerrisWheel3D(dc);

    // 10. Vintage Lamp Posts flanking the Fountain Plaza
    for (int side = -1; side <= 1; side += 2) {
        Vec3 lp(side * 3.4f, 0.02f, 4.4f);
        dc.bindMaterial(0, Vec3(0.18f, 0.20f, 0.24f), 1, 1, 0.5f, 32.0f);
        dc.drawMesh(gCyl, Mat4::translate(lp.x, 1.4f, lp.z) * Mat4::scale(0.12f, 2.8f, 0.12f));
        dc.drawMesh(gCyl, Mat4::translate(lp.x, 0.14f, lp.z) * Mat4::scale(0.32f, 0.26f, 0.32f));
        Vec3 lampGlow = Vec3(1.0f, 0.88f, 0.52f) * (0.12f + 1.3f * gNight);
        dc.bindMaterial(0, Vec3(0.98f, 0.92f, 0.72f), 1, 1, 0.8f, 48.0f, lampGlow);
        dc.drawMesh(gSphere, Mat4::translate(lp.x, 2.92f, lp.z) * Mat4::scale(0.34f, 0.34f, 0.34f));
    }

    // 11. Foreground Corner Picket Fences & Bushes
    for (int side = -1; side <= 1; side += 2) {
        float fx = side * 7.8f;
        float fz = 8.4f;
        dc.bindMaterial(gTex.wood, Vec3(0.82f, 0.60f, 0.42f), 1, 1, 0.2f, 16.0f);
        dc.drawMesh(gBox, Mat4::translate(fx, 0.45f, fz) * Mat4::scale(3.2f, 0.10f, 0.08f));
        dc.drawMesh(gBox, Mat4::translate(fx, 0.85f, fz) * Mat4::scale(3.2f, 0.10f, 0.08f));
        for (int p = -1; p <= 1; ++p) {
            dc.drawMesh(gBox, Mat4::translate(fx + p * 1.1f, 0.55f, fz) * Mat4::scale(0.18f, 1.1f, 0.12f));
            dc.drawMesh(gPyramid, Mat4::translate(fx + p * 1.1f, 1.18f, fz) * Mat4::rotateY(PI * 0.25f) * Mat4::scale(0.19f, 0.22f, 0.19f));
        }
        // Bush & Flowers
        dc.bindMaterial(gTex.grass, Vec3(0.45f, 0.82f, 0.38f), 2, 2, 0.1f, 8.0f);
        dc.drawMesh(gSphere, Mat4::translate(fx - 0.5f, 0.50f, fz - 0.45f) * Mat4::scale(1.1f, 0.85f, 0.9f));
        dc.drawMesh(gSphere, Mat4::translate(fx + 0.5f, 0.55f, fz - 0.45f) * Mat4::scale(1.2f, 0.95f, 0.9f));
    }

    // 12. Animated 3D Clouds & Flapping Birds
    Vec3 cloudTint = lerp3(Vec3(0.98f, 0.98f, 1.0f), Vec3(0.32f, 0.38f, 0.52f), gNight);
    cloudTint = lerp3(cloudTint, Vec3(0.65f, 0.70f, 0.76f), gRain * 0.5f);
    dc.bindMaterial(0, cloudTint, 1, 1, 0.05f, 8.0f);
    for (const auto& c : gClouds) {
        Mat4 cm = Mat4::translate(c.x, c.y, c.z) * Mat4::scale(c.scale, c.scale, c.scale);
        dc.drawMesh(gSphere, cm * Mat4::scale(2.4f, 1.25f, 1.4f));
        dc.drawMesh(gSphere, cm * Mat4::translate(-1.1f, -0.15f, 0.2f) * Mat4::scale(1.5f, 0.95f, 1.2f));
        dc.drawMesh(gSphere, cm * Mat4::translate( 1.1f, -0.15f, -0.1f) * Mat4::scale(1.6f, 1.00f, 1.2f));
    }

    dc.bindMaterial(0, Vec3(0.16f, 0.16f, 0.20f), 1, 1, 0.2f, 16.0f);
    for (const auto& b : gBirds) {
        float flap = 0.55f * std::sin(b.wingPhase);
        Mat4 bm = Mat4::translate(b.x, b.y, b.z);
        dc.drawMesh(gBox, bm * Mat4::scale(0.34f, 0.08f, 0.12f));
        dc.drawMesh(gBox, bm * Mat4::translate(0.0f, 0.03f, 0.18f) * Mat4::rotateX(flap) * Mat4::scale(0.12f, 0.03f, 0.36f));
        dc.drawMesh(gBox, bm * Mat4::translate(0.0f, 0.03f, -0.18f) * Mat4::rotateX(-flap) * Mat4::scale(0.12f, 0.03f, 0.36f));
    }

    drawExtraFair(dc);

    // 13. Three Walking 3D Carnival Visitors (carrying umbrellas / raincoat in rain!)
    drawVisitor3D(dc, Vec3(gHumanX[0], 0.02f, 6.9f), gHumanDir[0], 1.00f, Vec3(0.12f, 0.32f, 0.88f), 0, gWalkPhase);
    drawVisitor3D(dc, Vec3(gHumanX[1], 0.02f, 7.6f), gHumanDir[1], 0.98f, Vec3(0.62f, 0.14f, 0.78f), 1, gWalkPhase + 1.2f);
    drawVisitor3D(dc, Vec3(gHumanX[2], 0.02f, 6.7f), gHumanDir[2], 0.72f, Vec3(0.96f, 0.86f, 0.12f), 2, gWalkPhase * 1.15f + 2.4f);
}

// ============================================================================
// 7. HUD RENDERING (2D Overlay Text & Control Strip)
// ============================================================================
void drawHudRect(float x, float y, float w, float h, Vec3 col, float a) {
    glUniform1i(glGetUniformLocation(gHudProg, "uUseTex"), 0);
    glUniform4f(glGetUniformLocation(gHudProg, "uRect"), x, y, w, h);
    glUniform4f(glGetUniformLocation(gHudProg, "uColor"), col.x, col.y, col.z, a);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void drawHudText(float x, float y, float charW, float charH, const char* txt, Vec3 col) {
    glUniform1i(glGetUniformLocation(gHudProg, "uUseTex"), 1);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, gTex.hudFont);
    glUniform4f(glGetUniformLocation(gHudProg, "uColor"), col.x, col.y, col.z, 1.0f);
    GLint locRect = glGetUniformLocation(gHudProg, "uRect");

    // Note: hudFont was uploaded row 0 at top -> v=0..1 maps top-to-bottom per cell
    float uStep = 1.0f / 16.0f;
    float vStep = 1.0f / 4.0f;
    for (int i = 0; txt[i] != '\0'; ++i) {
        char ch = txt[i];
        if (ch >= 'a' && ch <= 'z') ch = ch - 'a' + 'A';
        int idx = ch - 32;
        if (idx < 0 || idx >= 64) idx = 0;
        float u0 = (idx % 16) * uStep;
        float v0 = (idx / 16) * vStep;
        float verts[] = {
            0, 0, u0,          v0,
            1, 0, u0 + uStep,  v0,
            1, 1, u0 + uStep,  v0 + vStep,
            0, 0, u0,          v0,
            1, 1, u0 + uStep,  v0 + vStep,
            0, 1, u0,          v0 + vStep
        };
        glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(verts), verts);
        glUniform4f(locRect, x + i * charW, y, charW, charH);
        glDrawArrays(GL_TRIANGLES, 0, 6);
    }
    // Restore default full quad UVs
    float defVerts[] = {
        0,0, 0,1,  1,0, 1,1,  1,1, 1,0,
        0,0, 0,1,  1,1, 1,0,  0,1, 0,0
    };
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(defVerts), defVerts);
}

// ============================================================================
// 8. DISPLAY, UPDATE, & INPUT CALLBACKS
// ============================================================================
void display() {
    float aspect = static_cast<float>(gWidth) / std::max(gHeight, 1);

    // Directional Sun/Moon Light
    Vec3 sunDir = normalize(Vec3(-0.45f, -0.82f, -0.35f));
    Vec3 moonDir = normalize(Vec3(0.40f, -0.78f, -0.45f));
    Vec3 dirLightDir = normalize(lerp3(sunDir, moonDir, gNight));
    Vec3 lightPos = dirLightDir * -45.0f;
    Mat4 lightView = Mat4::lookAt(lightPos, Vec3(0.0f, 0.5f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
    Mat4 lightProj = Mat4::ortho(-38.0f, 38.0f, -36.0f, 36.0f, 2.0f, 95.0f);
    Mat4 lightSpace = lightProj * lightView;

    // ------------------------------------------------------------------------
    // PASS 1: SHADOW MAP DEPTH PASS
    // ------------------------------------------------------------------------
    glViewport(0, 0, SHADOW_SIZE, SHADOW_SIZE);
    glBindFramebuffer(GL_FRAMEBUFFER, gShadowFBO);
    glClear(GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);
    glUseProgram(gShadowProg);
    glUniformMatrix4fv(glGetUniformLocation(gShadowProg, "uLightSpace"), 1, GL_FALSE, lightSpace.m);

    DrawContext shadowDC;
    shadowDC.depthOnly = true;
    shadowDC.prog = gShadowProg;
    shadowDC.locModel = glGetUniformLocation(gShadowProg, "uModel");
    glCullFace(GL_FRONT);
    drawSceneGeometry(shadowDC);
    glCullFace(GL_BACK);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // ------------------------------------------------------------------------
    // PASS 2: SKY GRADIENT + SUN/MOON + STARS
    // ------------------------------------------------------------------------
    glViewport(0, 0, gWidth, gHeight);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    float day = 1.0f - gNight;
    Vec3 skyTop = lerp3(lerp3(Vec3(0.18f, 0.54f, 0.88f), Vec3(0.02f, 0.04f, 0.14f), gNight),
                        Vec3(0.32f, 0.38f, 0.46f), gRain * 0.55f * day);
    Vec3 skyHor = lerp3(lerp3(Vec3(0.86f, 0.90f, 0.92f), Vec3(0.10f, 0.16f, 0.32f), gNight),
                        Vec3(0.50f, 0.56f, 0.64f), gRain * 0.55f * day);

    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glUseProgram(gSkyProg);
    glUniform3f(glGetUniformLocation(gSkyProg, "uSkyTop"), skyTop.x, skyTop.y, skyTop.z);
    glUniform3f(glGetUniformLocation(gSkyProg, "uSkyHorizon"), skyHor.x, skyHor.y, skyHor.z);
    float celY = gIsNight ? (0.62f + 0.22f * gNight) : (0.84f - 0.32f * gNight);
    float celVis = (gNight > 0.5f) ? gNight * (1.0f - 0.45f * gRain) : (1.0f - gNight) * (1.0f - 0.55f * gRain);
    Vec3 celCol = (gNight > 0.5f) ? Vec3(0.95f, 0.97f, 1.0f) : Vec3(1.0f, 0.88f, 0.28f);
    glUniform2f(glGetUniformLocation(gSkyProg, "uCelestialUV"), 0.84f, celY);
    glUniform3f(glGetUniformLocation(gSkyProg, "uCelestialColor"), celCol.x, celCol.y, celCol.z);
    glUniform1f(glGetUniformLocation(gSkyProg, "uCelestialAlpha"), celVis);
    glUniform1f(glGetUniformLocation(gSkyProg, "uIsMoon"), gNight > 0.5f ? 1.0f : 0.0f);
    glUniform1f(glGetUniformLocation(gSkyProg, "uTime"), gTime);
    glUniform1f(glGetUniformLocation(gSkyProg, "uNightFactor"), gNight);
    glUniform1f(glGetUniformLocation(gSkyProg, "uRainFactor"), gRain);
    glUniform1f(glGetUniformLocation(gSkyProg, "uAspect"), aspect);
    glBindVertexArray(gSkyVAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);

    // ------------------------------------------------------------------------
    // PASS 3: 3D PERSPECTIVE SCENE WITH PHONG LIGHTING, TEXTURES & SHADOWS
    // ------------------------------------------------------------------------
    Vec3 camFwd = getCamForward();
    Mat4 view = Mat4::lookAt(gCamPos, gCamPos + camFwd, Vec3(0.0f, 1.0f, 0.0f));
    Mat4 proj = Mat4::perspective(gCamFov * PI / 180.0f, aspect, 0.2f, 120.0f);

    glUseProgram(gSceneProg);
    glUniformMatrix4fv(glGetUniformLocation(gSceneProg, "uView"), 1, GL_FALSE, view.m);
    glUniformMatrix4fv(glGetUniformLocation(gSceneProg, "uProj"), 1, GL_FALSE, proj.m);
    glUniformMatrix4fv(glGetUniformLocation(gSceneProg, "uLightSpace"), 1, GL_FALSE, lightSpace.m);
    glUniform3f(glGetUniformLocation(gSceneProg, "uViewPos"), gCamPos.x, gCamPos.y, gCamPos.z);
    glUniform3f(glGetUniformLocation(gSceneProg, "uDirLightDir"), dirLightDir.x, dirLightDir.y, dirLightDir.z);

    Vec3 dirCol = lerp3(Vec3(1.05f, 0.98f, 0.86f), Vec3(0.24f, 0.30f, 0.48f), gNight) * (1.0f - 0.35f * gRain);
    Vec3 ambCol = lerp3(Vec3(0.40f, 0.42f, 0.46f), Vec3(0.11f, 0.14f, 0.24f), gNight);
    glUniform3f(glGetUniformLocation(gSceneProg, "uDirLightColor"), dirCol.x, dirCol.y, dirCol.z);
    glUniform3f(glGetUniformLocation(gSceneProg, "uAmbientColor"), ambCol.x, ambCol.y, ambCol.z);
    glUniform3f(glGetUniformLocation(gSceneProg, "uFogColor"), skyHor.x, skyHor.y, skyHor.z);
    glUniform1f(glGetUniformLocation(gSceneProg, "uFogDensity"), 0.015f + 0.010f * gRain);
    glUniform1f(glGetUniformLocation(gSceneProg, "uShadowStrength"), (1.0f - 0.35f * gRain) * (0.78f - 0.25f * gNight));

    // Bind Shadow Map & Diffuse Texture Units
    glUniform1i(glGetUniformLocation(gSceneProg, "uDiffuseTex"), 0);
    glUniform1i(glGetUniformLocation(gSceneProg, "uShadowMap"), 1);
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, gShadowTex);

    // Build dynamic Point Lights (Entry Gate, Lamp Posts, Stalls, Fireworks Flash)
    std::vector<PointLight> pls;
    float nightBoost = 0.25f + 1.25f * gNight;
    pls.push_back({Vec3( 0.0f, 3.8f, 1.5f), Vec3(1.0f, 0.85f, 0.45f) * nightBoost, 9.0f});
    pls.push_back({Vec3(-3.4f, 3.0f, 4.4f), Vec3(1.0f, 0.82f, 0.45f) * nightBoost, 8.5f});
    pls.push_back({Vec3( 3.4f, 3.0f, 4.4f), Vec3(1.0f, 0.82f, 0.45f) * nightBoost, 8.5f});
    pls.push_back({Vec3(-6.2f, 2.5f, 1.8f), Vec3(1.0f, 0.55f, 0.22f) * nightBoost * (0.5f + 0.5f * std::sin(gTime * 5.2f)), 6.5f});
    pls.push_back({Vec3( 5.8f, 2.5f, 1.8f), Vec3(0.25f, 0.95f, 0.85f) * nightBoost * (0.5f + 0.5f * std::sin(gTime * 5.2f + 1.7f)), 6.5f});
    pls.push_back({Vec3( 8.2f, 2.5f, 4.4f), Vec3(0.75f, 0.35f, 1.00f) * nightBoost * (0.5f + 0.5f * std::sin(gTime * 5.2f + 3.1f)), 6.5f});
    const Vec3 lp[5] = {{-16,3,5}, {16,4,4}, {17,3,11}, {0,4,21}, {0,4,15}};
    for (int i = 0; i < 5; ++i) pls.push_back({lp[i], Vec3(1.0f, 0.75f, 0.45f) * (1.3f * gNight), 10.0f});
    if (gFlashStrength > 0.01f) {
        pls.push_back({gFlashPos, gFlashColor * (gFlashStrength * 2.8f), 22.0f});
    }
    int nPL = std::min<int>(static_cast<int>(pls.size()), 16);
    glUniform1i(glGetUniformLocation(gSceneProg, "uNumPLights"), nPL);
    for (int i = 0; i < nPL; ++i) {
        char buf[64];
        std::snprintf(buf, sizeof(buf), "uPLightPos[%d]", i);
        glUniform3f(glGetUniformLocation(gSceneProg, buf), pls[i].pos.x, pls[i].pos.y, pls[i].pos.z);
        std::snprintf(buf, sizeof(buf), "uPLightColor[%d]", i);
        glUniform3f(glGetUniformLocation(gSceneProg, buf), pls[i].color.x, pls[i].color.y, pls[i].color.z);
        std::snprintf(buf, sizeof(buf), "uPLightRadius[%d]", i);
        glUniform1f(glGetUniformLocation(gSceneProg, buf), pls[i].radius);
    }

    DrawContext sceneDC;
    sceneDC.depthOnly = false;
    sceneDC.prog = gSceneProg;
    sceneDC.locModel     = glGetUniformLocation(gSceneProg, "uModel");
    sceneDC.locUseTex    = glGetUniformLocation(gSceneProg, "uUseTexture");
    sceneDC.locTexScale  = glGetUniformLocation(gSceneProg, "uTexScale");
    sceneDC.locTexOffset = glGetUniformLocation(gSceneProg, "uTexOffset");
    sceneDC.locTint      = glGetUniformLocation(gSceneProg, "uColorTint");
    sceneDC.locAlpha     = glGetUniformLocation(gSceneProg, "uAlpha");
    sceneDC.locSpec      = glGetUniformLocation(gSceneProg, "uSpecularStr");
    sceneDC.locShin      = glGetUniformLocation(gSceneProg, "uShininess");
    sceneDC.locEmis      = glGetUniformLocation(gSceneProg, "uEmissive");
    drawSceneGeometry(sceneDC);

    // ------------------------------------------------------------------------
    // PASS 4: PARTICLES (FOUNTAIN WATER, FIREWORKS, RAIN)
    // ------------------------------------------------------------------------
    glDepthMask(GL_FALSE);
    glEnable(GL_PROGRAM_POINT_SIZE);

    // 4a. Water Fountain Particles (Alpha-blended)
    struct PVert { float x, y, z, r, g, b, a, sz; };
    std::vector<PVert> waterVerts;
    for (const auto& wp : gWaterParticles) {
        if (!wp.active) continue;
        float t = wp.life / wp.maxLife;
        waterVerts.push_back({wp.pos.x, wp.pos.y, wp.pos.z, 0.78f, 0.93f, 1.0f, 0.85f * (1.0f - t), 0.14f});
    }
    if (!waterVerts.empty()) {
        glUseProgram(gParticleProg);
        glUniformMatrix4fv(glGetUniformLocation(gParticleProg, "uView"), 1, GL_FALSE, view.m);
        glUniformMatrix4fv(glGetUniformLocation(gParticleProg, "uProj"), 1, GL_FALSE, proj.m);
        glUniform1f(glGetUniformLocation(gParticleProg, "uScreenH"), static_cast<float>(gHeight));
        glUniform1i(glGetUniformLocation(gParticleProg, "uMode"), 1);
        glBindVertexArray(gPartVAO);
        glBindBuffer(GL_ARRAY_BUFFER, gPartVBO);
        glBufferData(GL_ARRAY_BUFFER, waterVerts.size() * sizeof(PVert), waterVerts.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(waterVerts.size()));
    }

    // 4b. Firework Particles (Additive Glow)
    if (!gFireworks.empty()) {
        std::vector<PVert> fwVerts;
        for (const auto& fp : gFireworks) {
            float t = clampf(fp.life / fp.maxLife, 0.0f, 1.0f);
            float alpha = fp.isRocket ? 1.0f : (1.0f - t * t);
            float sz = fp.isRocket ? 0.34f : 0.32f * (1.0f - 0.45f * t);
            fwVerts.push_back({fp.pos.x, fp.pos.y, fp.pos.z, fp.color.x, fp.color.y, fp.color.z, alpha, sz});
        }
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);
        glUseProgram(gParticleProg);
        glUniformMatrix4fv(glGetUniformLocation(gParticleProg, "uView"), 1, GL_FALSE, view.m);
        glUniformMatrix4fv(glGetUniformLocation(gParticleProg, "uProj"), 1, GL_FALSE, proj.m);
        glUniform1f(glGetUniformLocation(gParticleProg, "uScreenH"), static_cast<float>(gHeight));
        glUniform1i(glGetUniformLocation(gParticleProg, "uMode"), 0);
        glBindVertexArray(gPartVAO);
        glBindBuffer(GL_ARRAY_BUFFER, gPartVBO);
        glBufferData(GL_ARRAY_BUFFER, fwVerts.size() * sizeof(PVert), fwVerts.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_POINTS, 0, static_cast<GLsizei>(fwVerts.size()));
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    // 4c. 3D Rain Lines
    if (gRain > 0.01f) {
        struct LVert { float x, y, z, r, g, b, a; };
        std::vector<LVert> rVerts;
        rVerts.reserve(gRainDrops.size() * 2);
        for (const auto& d : gRainDrops) {
            rVerts.push_back({d.x, d.y, d.z, 0.78f, 0.88f, 1.0f, 0.48f * gRain});
            rVerts.push_back({d.x - 0.09f, d.y - 0.55f, d.z, 0.78f, 0.88f, 1.0f, 0.16f * gRain});
        }
        glUseProgram(gLineProg);
        glUniformMatrix4fv(glGetUniformLocation(gLineProg, "uView"), 1, GL_FALSE, view.m);
        glUniformMatrix4fv(glGetUniformLocation(gLineProg, "uProj"), 1, GL_FALSE, proj.m);
        glBindVertexArray(gLineVAO);
        glBindBuffer(GL_ARRAY_BUFFER, gLineVBO);
        glBufferData(GL_ARRAY_BUFFER, rVerts.size() * sizeof(LVert), rVerts.data(), GL_DYNAMIC_DRAW);
        glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(rVerts.size()));
    }
    glDepthMask(GL_TRUE);

    // ------------------------------------------------------------------------
    // PASS 5: ON-SCREEN HUD
    // ------------------------------------------------------------------------
    glDisable(GL_DEPTH_TEST);
    glUseProgram(gHudProg);
    glBindVertexArray(gHudVAO);
    glBindBuffer(GL_ARRAY_BUFFER, gHudVBO);

    drawHudRect(-0.98f, 0.83f, 1.96f, 0.14f, Vec3(0.05f, 0.07f, 0.12f), 0.58f);
    char status[160];
    std::snprintf(status, sizeof(status),
        "M:DAY/NIGHT(%s)  N:RAIN(%s)  F:FIREWORKS  UP/DN:WHEEL(%+dX)  C:CAM(%d/8)  WASD+MOUSE:MOVE",
        gIsNight ? "NIGHT" : "DAY", gIsRaining ? "ON" : "OFF", gWheelSpeed, gCamPreset + 1);
    drawHudText(-0.96f, 0.875f, 0.021f, 0.045f, status, Vec3(0.96f, 0.96f, 0.92f));
    drawHudRect(-0.98f, 0.76f, 1.96f, 0.07f, Vec3(0.05f, 0.07f, 0.12f), 0.58f);
    drawHudText(-0.96f, 0.772f, 0.021f, 0.045f, "R:RIDES ON/OFF  G:FIREWORK SHOW  Q/E:HEIGHT  SCROLL:ZOOM", Vec3(1.0f, 0.86f, 0.4f));
    glEnable(GL_DEPTH_TEST);

    glutSwapBuffers();
}

void timer(int value) {
    float dt = 0.016f;
    gTime += dt;

    // Camera keyboard movement (WASD + QE)
    Vec3 fwd = getCamForward();
    Vec3 right = normalize(cross(fwd, Vec3(0.0f, 1.0f, 0.0f)));
    float moveSpd = 8.0f * dt;
    if (gKeyDown['w'] || gKeyDown['W']) gCamPos = gCamPos + fwd * moveSpd;
    if (gKeyDown['s'] || gKeyDown['S']) gCamPos = gCamPos - fwd * moveSpd;
    if (gKeyDown['a'] || gKeyDown['A']) gCamPos = gCamPos - right * moveSpd;
    if (gKeyDown['d'] || gKeyDown['D']) gCamPos = gCamPos + right * moveSpd;
    if (gKeyDown['q'] || gKeyDown['Q']) gCamPos.y -= moveSpd;
    if (gKeyDown['e'] || gKeyDown['E']) gCamPos.y += moveSpd;
    gCamPos.y = clampf(gCamPos.y, 0.8f, 24.0f);

    // Ferris Wheel Rotation (-3x to +3x)
    if (gRidesOn) {
        gWheelAngle += gWheelSpeed * 0.45f * dt;
        gRideAngle  += gWheelSpeed * 0.60f * dt;
    }
    static float showTimer = 0.0f;
    showTimer += dt;
    if (gFireShow && showTimer > 0.6f) { showTimer = 0.0f; spawnFireworkRocket(); }

    // Walking 3D Visitors
    gWalkPhase += 5.5f * dt;
    gHumanX[0] += 1.05f * dt * gHumanDir[0];
    if (gHumanX[0] > -0.8f) { gHumanX[0] = -0.8f; gHumanDir[0] = -1.0f; }
    if (gHumanX[0] < -4.2f) { gHumanX[0] = -4.2f; gHumanDir[0] =  1.0f; }

    gHumanX[1] += 0.90f * dt * gHumanDir[1];
    if (gHumanX[1] >  3.2f) { gHumanX[1] =  3.2f; gHumanDir[1] = -1.0f; }
    if (gHumanX[1] <  0.2f) { gHumanX[1] =  0.2f; gHumanDir[1] =  1.0f; }

    gHumanX[2] += 1.25f * dt * gHumanDir[2];
    if (gHumanX[2] >  5.5f) { gHumanX[2] =  5.5f; gHumanDir[2] = -1.0f; }
    if (gHumanX[2] <  2.5f) { gHumanX[2] =  2.5f; gHumanDir[2] =  1.0f; }

    // Animated Clouds & Birds
    for (auto& c : gClouds) {
        c.x += c.speed * dt;
        if (c.x > 22.0f) c.x = -22.0f;
    }
    for (auto& b : gBirds) {
        b.x += b.speed * dt;
        b.wingPhase += 7.2f * dt;
        if (b.x > 20.0f) b.x = -20.0f;
    }

    // Animated Water Fountain Particles (rise & fall back into circular pool)
    Vec3 fOrigin(0.0f, 1.72f, 5.2f);
    for (auto& wp : gWaterParticles) {
        if (!wp.active) {
            wp.life += dt;
            if (wp.life >= wp.maxLife * 0.4f) {
                wp.active = true;
                float ang = randf(0.0f, 2.0f * PI);
                float spdOut = randf(0.25f, 1.25f);
                wp.pos = fOrigin;
                wp.vel = Vec3(spdOut * std::cos(ang), randf(2.9f, 4.4f), spdOut * std::sin(ang));
                wp.life = 0.0f;
                wp.maxLife = randf(1.0f, 1.5f);
            }
        } else {
            wp.life += dt;
            wp.vel.y -= 6.8f * dt; // Gravity brings water particles back down!
            wp.pos = wp.pos + wp.vel * dt;
            if (wp.pos.y <= 0.28f || wp.life >= wp.maxLife) {
                wp.active = false;
                wp.life = 0.0f;
            }
        }
    }

    // Also launch a celebratory firework trail behind rockets
    for (size_t i = 0; i < gFireworks.size();) {
        auto& fp = gFireworks[i];
        fp.life += dt;
        if (fp.isRocket) {
            fp.vel.y -= 1.2f * dt;
            fp.pos = fp.pos + fp.vel * dt;
            if (fp.life >= fp.maxLife) {
                Vec3 p = fp.pos, col = fp.color;
                gFireworks.erase(gFireworks.begin() + i);
                explodeFirework(p, col);
                continue;
            }
        } else {
            fp.vel.y -= 2.8f * dt;
            fp.vel = fp.vel * 0.985f;
            fp.pos = fp.pos + fp.vel * dt;
            if (fp.life >= fp.maxLife || fp.pos.y < 0.05f) {
                gFireworks.erase(gFireworks.begin() + i);
                continue;
            }
        }
        ++i;
    }
    gFlashStrength = std::max(0.0f, gFlashStrength - 1.8f * dt);

    // Day/Night & Rain Smooth Transitions
    if (gIsNight && gNight < 1.0f) gNight = std::min(1.0f, gNight + 1.1f * dt);
    if (!gIsNight && gNight > 0.0f) gNight = std::max(0.0f, gNight - 1.1f * dt);

    if (gIsRaining && gRain < 1.0f) gRain = std::min(1.0f, gRain + 1.5f * dt);
    if (!gIsRaining && gRain > 0.0f) gRain = std::max(0.0f, gRain - 1.5f * dt);

    if (gRain > 0.01f) {
        for (auto& d : gRainDrops) {
            d.y -= 14.5f * dt;
            d.x -= 2.4f * dt;
            if (d.y < 0.0f) {
                d.y = randf(12.0f, 16.0f);
                d.x = randf(-28.0f, 28.0f);
                d.z = randf(-16.0f, 30.0f);
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void keyboardDown(unsigned char key, int x, int y) {
    gKeyDown[key] = true;
    if (key == 'm' || key == 'M') gIsNight = !gIsNight;
    else if (key == 'n' || key == 'N') gIsRaining = !gIsRaining;
    else if (key == 'f' || key == 'F') spawnFireworkRocket();
    else if (key == 'r' || key == 'R') gRidesOn = !gRidesOn;
    else if (key == 'g' || key == 'G') gFireShow = !gFireShow;
    else if (key == 'c' || key == 'C') setCameraPreset(gCamPreset + 1);
}

void keyboardUp(unsigned char key, int x, int y) {
    gKeyDown[key] = false;
}

void specialKeys(int key, int x, int y) {
    if (key == GLUT_KEY_UP && gWheelSpeed < 3) gWheelSpeed++;
    else if (key == GLUT_KEY_DOWN && gWheelSpeed > -3) gWheelSpeed--;
}

void mouseBtn(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        gMouseDrag = (state == GLUT_DOWN);
        gLastMouseX = x;
        gLastMouseY = y;
    } else if (button == 3 && state == GLUT_DOWN) {
        gCamFov = clampf(gCamFov - 2.5f, 25.0f, 70.0f);
    } else if (button == 4 && state == GLUT_DOWN) {
        gCamFov = clampf(gCamFov + 2.5f, 25.0f, 70.0f);
    }
}

void mouseMotion(int x, int y) {
    if (!gMouseDrag) return;
    gCamYaw   += (x - gLastMouseX) * 0.25f;
    gCamPitch = clampf(gCamPitch - (y - gLastMouseY) * 0.25f, -75.0f, 65.0f);
    gLastMouseX = x;
    gLastMouseY = y;
}

void reshape(int w, int h) {
    gWidth = std::max(w, 1);
    gHeight = std::max(h, 1);
}

// ============================================================================
// 9. INITIALIZATION & ENTRY POINT
// ============================================================================
void initGLResources() {
    gShadowProg   = createProgram(SHADOW_VS, SHADOW_FS);
    gSceneProg    = createProgram(SCENE_VS, SCENE_FS);
    gSkyProg      = createProgram(SKY_VS, SKY_FS);
    gParticleProg = createProgram(PARTICLE_VS, PARTICLE_FS);
    gLineProg     = createProgram(LINE_VS, LINE_FS);
    gHudProg      = createProgram(HUD_VS, HUD_FS);

    // Shadow Map FBO
    glGenFramebuffers(1, &gShadowFBO);
    glGenTextures(1, &gShadowTex);
    glBindTexture(GL_TEXTURE_2D, gShadowTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_SIZE, SHADOW_SIZE, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float border[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, border);
    glBindFramebuffer(GL_FRAMEBUFFER, gShadowFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, gShadowTex, 0);
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    // 3D Geometry Meshes
    gBox     = buildBoxMesh();
    gPlane   = buildPlaneMesh(40, 72.0f);
    gSphere  = buildSphereMesh(18, 28);
    gCyl     = buildCylinderMesh(28, 1.0f);
    gCone    = buildCylinderMesh(28, 0.0f);
    gTorus   = buildTorusMesh(1.0f, 0.022f, 48, 12);
    gPyramid = buildPyramidMesh();

    // Sky fullscreen quad
    float skyQuad[] = {-1,-1, 1,-1, 1,1, -1,-1, 1,1, -1,1};
    glGenVertexArrays(1, &gSkyVAO);
    glGenBuffers(1, &gSkyVBO);
    glBindVertexArray(gSkyVAO);
    glBindBuffer(GL_ARRAY_BUFFER, gSkyVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(skyQuad), skyQuad, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Dynamic Particles VAO
    glGenVertexArrays(1, &gPartVAO);
    glGenBuffers(1, &gPartVBO);
    glBindVertexArray(gPartVAO);
    glBindBuffer(GL_ARRAY_BUFFER, gPartVBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 1, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(7 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // Dynamic Lines VAO
    glGenVertexArrays(1, &gLineVAO);
    glGenBuffers(1, &gLineVBO);
    glBindVertexArray(gLineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, gLineVBO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 7 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // HUD Quad VAO
    float hudQuad[] = {0,0, 0,1, 1,0, 1,1, 1,1, 1,0, 0,0, 0,1, 1,1, 1,0, 0,1, 0,0};
    glGenVertexArrays(1, &gHudVAO);
    glGenBuffers(1, &gHudVBO);
    glBindVertexArray(gHudVAO);
    glBindBuffer(GL_ARRAY_BUFFER, gHudVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(hudQuad), hudQuad, GL_DYNAMIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    initTextures();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitContextVersion(3, 3);
    glutInitContextProfile(GLUT_CORE_PROFILE);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH | GLUT_MULTISAMPLE);
    glutInitWindowSize(gWidth, gHeight);
    glutInitWindowPosition(40, 40);
    glutCreateWindow("Village Fair 3D - GLSL Phong, Shadow Mapping, Fireworks & Fountain");

    if (!gladLoadGL()) {
        std::printf("Failed to initialize GLAD\n");
        return 1;
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    initGLResources();
    initEntities();
    setCameraPreset(0);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboardDown);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouseBtn);
    glutMotionFunc(mouseMotion);
    glutTimerFunc(16, timer, 0);
    glutMainLoop();
    return 0;
}