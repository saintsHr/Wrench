/*
MIT License

Copyright (c) 2026 saintsHr

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#include "wrench/renderer/mesh.hpp"
#include "wrench/utils/log.hpp"
#include "wrench/utils/math.hpp"
#include "wrench/utils/vector/vec3.hpp"
#include <cstddef>
#include <glad.h>
#include <cmath>

namespace {

Wrench::Vec3 calculateNormal(
    const Wrench::Vec3& a,
    const Wrench::Vec3& b,
    const Wrench::Vec3& c
) {
    return Wrench::Vec3::cross(b - a, c - a).normalized();
}

void addTriangle(
    Wrench::Renderer::MeshData& data,
    const Wrench::Vec3& a,
    const Wrench::Vec3& b,
    const Wrench::Vec3& c,
    const Wrench::Vec2& uvA,
    const Wrench::Vec2& uvB,
    const Wrench::Vec2& uvC
) {
    Wrench::Vec3 normal = calculateNormal(a, b, c);

    unsigned int base = static_cast<unsigned int>(data.vertices.size());

    data.vertices.push_back(Wrench::Renderer::Vertex(a, normal, uvA));
    data.vertices.push_back(Wrench::Renderer::Vertex(b, normal, uvB));
    data.vertices.push_back(Wrench::Renderer::Vertex(c, normal, uvC));

    data.indices.push_back(base);
    data.indices.push_back(base + 1);
    data.indices.push_back(base + 2);
}

void addQuad(
    Wrench::Renderer::MeshData& data,
    const Wrench::Vec3& a,
    const Wrench::Vec3& b,
    const Wrench::Vec3& c,
    const Wrench::Vec3& d
) {
    addTriangle(
        data, a, b, c,
        Wrench::Vec2(0.0f, 0.0f),
        Wrench::Vec2(0.0f, 1.0f),
        Wrench::Vec2(1.0f, 1.0f)
    );

    addTriangle(
        data, a, c, d,
        Wrench::Vec2(0.0f, 0.0f),
        Wrench::Vec2(1.0f, 1.0f),
        Wrench::Vec2(1.0f, 0.0f)
    );
}

}

namespace Wrench::Renderer {

Mesh::Mesh(const MeshData& data) {
	glCreateVertexArrays(1, &vao_);
	glCreateBuffers(1, &vbo_);
	glCreateBuffers(1, &ebo_);

	Log(
		LogLevel::Debug,
		LogCategory::Renderer,
		"Creating mesh (VAO: {}, VBO: {}, EBO: {}).",
		vao_,
		vbo_,
		ebo_
	);

	upload(data);

	Log(
		LogLevel::Debug,
		LogCategory::Renderer,
		"Mesh created with {} vertices and {} indices.",
		data.vertices.size(),
		data.indices.size()
	);
}

Mesh::~Mesh() {
	Log(
		LogLevel::Debug,
		LogCategory::Renderer,
		"Destroying mesh (VAO: {}, VBO: {}, EBO: {}).",
		vao_,
		vbo_,
		ebo_
	);

	glDeleteBuffers(1, &ebo_);
	glDeleteBuffers(1, &vbo_);
	glDeleteVertexArrays(1, &vao_);

	ebo_ = 0;
	vbo_ = 0;
	vao_ = 0;
}

Mesh::Mesh(Mesh&& other) noexcept {
	Log(
		LogLevel::Debug,
		LogCategory::Renderer,
		"Moving mesh handles from VAO: {}, VBO: {}, EBO: {}.",
		other.vao_,
		other.vbo_,
		other.ebo_
	);

	this->ebo_ = other.ebo_;
	this->vbo_ = other.vbo_;
	this->vao_ = other.vao_;

	other.ebo_ = 0;
	other.vbo_ = 0;
	other.vao_ = 0;
}

Mesh::Mesh() {
    Log(
        LogLevel::Info,
        LogCategory::Renderer,
        "Creating empty mesh."
    );
}

Mesh& Mesh::operator=(Mesh&& other) noexcept {
	if (this == &other) return *this;

	Log(
		LogLevel::Debug,
		LogCategory::Renderer,
		"Moving mesh handles (VAO: {}, VBO: {}, EBO: {}).",
		other.vao_,
		other.vbo_,
		other.ebo_
	);

 	glDeleteBuffers(1, &this->ebo_);
	glDeleteBuffers(1, &this->vbo_);
	glDeleteVertexArrays(1, &this->vao_);

	this->ebo_ = other.ebo_;
	this->vbo_ = other.vbo_;
	this->vao_ = other.vao_;

	other.ebo_ = 0;
	other.vbo_ = 0;
	other.vao_ = 0;

	return *this;
}

void Mesh::upload(const MeshData& data) {
    if (vao_ == 0) glCreateVertexArrays(1, &vao_);
    if (vbo_ == 0) glCreateBuffers(1, &vbo_);
    if (ebo_ == 0) glCreateBuffers(1, &ebo_);

	indexCount_ = data.indices.size();

	Log(
		LogLevel::Debug,
		LogCategory::Renderer,
		"Uploading mesh data (vertices {}, indices: {}).",
		data.vertices.size(),
		data.indices.size()
	);

	glNamedBufferData(
		vbo_,
		static_cast<GLsizeiptr>(data.vertices.size() * sizeof(Vertex)),
		data.vertices.data(),
		GL_STATIC_DRAW
	);

	glNamedBufferData(
		ebo_,
		static_cast<GLsizeiptr>(data.indices.size() * sizeof(unsigned int)),
		data.indices.data(),
		GL_STATIC_DRAW
	);

	glVertexArrayVertexBuffer(
		vao_, 0, vbo_, 0,
		sizeof(Vertex)
	);

	glVertexArrayElementBuffer(vao_, ebo_);

	glEnableVertexArrayAttrib(vao_, 0);
	glVertexArrayAttribFormat(
		vao_, 0, 3,
		GL_FLOAT, GL_FALSE,
		offsetof(Vertex, position)
	);
	glVertexArrayAttribBinding(vao_, 0, 0);

	glEnableVertexArrayAttrib(vao_, 1);
	glVertexArrayAttribFormat(
		vao_, 1, 3,
		GL_FLOAT, GL_FALSE,
		offsetof(Vertex, normal)
	);
	glVertexArrayAttribBinding(vao_, 1, 0);

	glEnableVertexArrayAttrib(vao_, 2);
	glVertexArrayAttribFormat(
		vao_, 2, 2,
		GL_FLOAT, GL_FALSE,
		offsetof(Vertex, uv)
	);
	glVertexArrayAttribBinding(vao_, 2, 0);

	Log(
		LogLevel::Debug,
		LogCategory::Renderer,
		"Mesh upload complete (VAO: {}, index count: {}).",
		vao_,
		indexCount_
	);
}

void Mesh::draw() {
	glBindVertexArray(vao_);
	glDrawElements(
		GL_TRIANGLES,
		static_cast<GLsizei>(indexCount_),
		GL_UNSIGNED_INT,
		nullptr
	);
}

}

namespace Wrench::Renderer::Primitives {

MeshData cube() {
    MeshData data;

    addQuad(data,
        {0.5f, -0.5f, -0.5f},
        {0.5f,  0.5f, -0.5f},
        {0.5f,  0.5f,  0.5f},
        {0.5f, -0.5f,  0.5f}
    );

    addQuad(data,
        {-0.5f, -0.5f,  0.5f},
        {-0.5f,  0.5f,  0.5f},
        {-0.5f,  0.5f, -0.5f},
        {-0.5f, -0.5f, -0.5f}
    );

    addQuad(data,
        {-0.5f, 0.5f, -0.5f},
        {-0.5f, 0.5f,  0.5f},
        { 0.5f, 0.5f,  0.5f},
        { 0.5f, 0.5f, -0.5f}
    );

    addQuad(data,
        {-0.5f, -0.5f,  0.5f},
        {-0.5f, -0.5f, -0.5f},
        { 0.5f, -0.5f, -0.5f},
        { 0.5f, -0.5f,  0.5f}
    );

    addQuad(data,
        { 0.5f, -0.5f, 0.5f},
        { 0.5f,  0.5f, 0.5f},
        {-0.5f,  0.5f, 0.5f},
        {-0.5f, -0.5f, 0.5f}
    );

    addQuad(data,
        {-0.5f, -0.5f, -0.5f},
        {-0.5f,  0.5f, -0.5f},
        { 0.5f,  0.5f, -0.5f},
        { 0.5f, -0.5f, -0.5f}
    );

    return data;
}

MeshData sphere(size_t widthSegments, size_t heightSegments) {
    MeshData data;

    widthSegments = widthSegments < 3 ? 3 : widthSegments;
    heightSegments = heightSegments < 2 ? 2 : heightSegments;

    const float radius = 0.5f;

    for (size_t i = 0; i <= heightSegments; ++i) {
        float stackAngle =
            Math::PI / 2.0f -
            static_cast<float>(i) *
            (Math::PI / static_cast<float>(heightSegments))
        ;

        float xy = radius * std::cos(stackAngle);
        float y = radius * std::sin(stackAngle);

        for (size_t j = 0; j <= widthSegments; ++j) {
            float sectorAngle =
                static_cast<float>(j) *
                (2.0f * Math::PI / static_cast<float>(widthSegments))
            ;

            float x = xy * std::cos(sectorAngle);
            float z = xy * std::sin(sectorAngle);

            Vec3 normal(x / radius, y / radius, z / radius);

            float u = static_cast<float>(j) / static_cast<float>(widthSegments);
            float v = static_cast<float>(i) / static_cast<float>(heightSegments);

            data.vertices.push_back(Vertex(
                {x, y, z},
                normal,
                {u, v}
            ));
        }
    }

    for (size_t i = 0; i < heightSegments; ++i) {
        size_t k1 = i * (widthSegments + 1);
        size_t k2 = k1 + widthSegments + 1;

        for (size_t j = 0; j < widthSegments; ++j, ++k1, ++k2) {
            if (i != 0) {
                data.indices.push_back(static_cast<unsigned int>(k1));
                data.indices.push_back(static_cast<unsigned int>(k1 + 1));
                data.indices.push_back(static_cast<unsigned int>(k2));
            }

            if (i != heightSegments - 1) {
                data.indices.push_back(static_cast<unsigned int>(k1 + 1));
                data.indices.push_back(static_cast<unsigned int>(k2 + 1));
                data.indices.push_back(static_cast<unsigned int>(k2));
            }
        }
    }

    return data;
}

MeshData cone(size_t radialSegments) {
    MeshData data;

    radialSegments = radialSegments < 3 ? 3 : radialSegments;

    const float radius = 0.5f;
    const float halfHeight = 0.5f;

    const Vec3 apex = Vec3(0.0f, halfHeight, 0.0f);

    for (size_t j = 0; j < radialSegments; ++j) {
        float angle0 =
            static_cast<float>(j) *
            (2.0f * Math::PI / static_cast<float>(radialSegments))
        ;

        float angle1 =
            static_cast<float>(j + 1) *
            (2.0f * Math::PI / static_cast<float>(radialSegments))
        ;

        float u0 = static_cast<float>(j) / static_cast<float>(radialSegments);
        float u1 = static_cast<float>(j + 1) / static_cast<float>(radialSegments);

        Vec3 a(
            radius * std::cos(angle0),
            -halfHeight,
            radius * std::sin(angle0)
        );

        Vec3 b(
            radius * std::cos(angle1),
            -halfHeight,
            radius * std::sin(angle1)
        );

        addTriangle(
            data,
            a,
            apex,
            b,
            Vec2(u0, 0.0f),
            Vec2((u0 + u1) * 0.5f, 1.0f),
            Vec2(u1, 0.0f)
        );

        addTriangle(
            data,
            {0.0f, -halfHeight, 0.0f},
            a,
            b,
            {0.5f, 0.5f},
            {0.5f + a.x, 0.5f + a.z},
            {0.5f + b.x, 0.5f + b.z}
        );
    }

    return data;
}

MeshData cylinder(size_t radialSegments) {
    MeshData data;

    radialSegments = radialSegments < 3 ? 3 : radialSegments;

    const float radius = 0.5f;
    const float halfHeight = 0.5f;

    for (size_t j = 0; j <= radialSegments; ++j) {
        float angle =
            static_cast<float>(j) *
            (2.0f * Math::PI / static_cast<float>(radialSegments))
        ;

        float x = std::cos(angle);
        float z = std::sin(angle);

        float u = static_cast<float>(j) / static_cast<float>(radialSegments);

        data.vertices.push_back(Vertex(
            {x * radius, halfHeight, z * radius},
            {x, 0.0f, z},
            {u, 1.0f}
        ));

        data.vertices.push_back(Vertex(
            {x * radius, -halfHeight, z * radius},
            {x, 0.0f, z},
            {u, 0.0f}
        ));
    }

    for (size_t j = 0; j < radialSegments; ++j) {
        size_t top0 = j * 2;
        size_t bottom0 = top0 + 1;
        size_t top1 = (j + 1) * 2;
        size_t bottom1 = top1 + 1;

        data.indices.push_back(static_cast<unsigned int>(top0));
        data.indices.push_back(static_cast<unsigned int>(top1));
        data.indices.push_back(static_cast<unsigned int>(bottom0));

        data.indices.push_back(static_cast<unsigned int>(top1));
        data.indices.push_back(static_cast<unsigned int>(bottom1));
        data.indices.push_back(static_cast<unsigned int>(bottom0));
    }

    for (size_t j = 0; j < radialSegments; ++j) {
        float angle0 =
            static_cast<float>(j) *
            (2.0f * Math::PI / static_cast<float>(radialSegments))
        ;

        float angle1 =
            static_cast<float>(j + 1) *
            (2.0f * Math::PI / static_cast<float>(radialSegments))
        ;

        Vec3 a(radius * std::cos(angle0), halfHeight, radius * std::sin(angle0));
        Vec3 b(radius * std::cos(angle1), halfHeight, radius * std::sin(angle1));

        addTriangle(
            data,
            {0.0f, halfHeight, 0.0f},
            b,
            a,
            {0.5f, 0.5f},
            {0.5f + b.x, 0.5f + b.z},
            {0.5f + a.x, 0.5f + a.z}
        );
    }

    for (size_t j = 0; j < radialSegments; ++j) {
        float angle0 =
            static_cast<float>(j) *
            (2.0f * Math::PI / static_cast<float>(radialSegments))
        ;

        float angle1 =
            static_cast<float>(j + 1) *
            (2.0f * Math::PI / static_cast<float>(radialSegments))
        ;

        Vec3 a(radius * std::cos(angle0), -halfHeight, radius * std::sin(angle0));
        Vec3 b(radius * std::cos(angle1), -halfHeight, radius * std::sin(angle1));

        addTriangle(
            data,
            {0.0f, -halfHeight, 0.0f},
            a,
            b,
            {0.5f, 0.5f},
            {0.5f + a.x, 0.5f + a.z},
            {0.5f + b.x, 0.5f + b.z}
        );
    }

    return data;
}

MeshData wedge() {
    MeshData data;

    const Vec3 a = Vec3(-0.5f, -0.5f, -0.5f);
    const Vec3 b = Vec3( 0.5f, -0.5f, -0.5f);
    const Vec3 c = Vec3( 0.5f, -0.5f,  0.5f);
    const Vec3 d = Vec3(-0.5f, -0.5f,  0.5f);

    const Vec3 e = Vec3(-0.5f,  0.5f,  0.5f);
    const Vec3 f = Vec3( 0.5f,  0.5f,  0.5f);

    addQuad(data, a, b, c, d);

    addQuad(data, a, e, f, b);

    addQuad(data, d, c, f, e);

    addTriangle(
        data, a, d, e,
        {0.0f, 0.0f}, {1.0f, 0.0f}, {1.0f, 1.0f}
    );

    addTriangle(
        data, b, f, c,
        {0.0f, 0.0f}, {0.5f, 1.0f}, {1.0f, 0.0f}
    );

    return data;
}

MeshData capsule(size_t radialSegments, size_t hemisphereSegments) {
    MeshData data;

    radialSegments = radialSegments < 3 ? 3 : radialSegments;
    hemisphereSegments = hemisphereSegments < 1 ? 1 : hemisphereSegments;

    const float radius = 0.25f;
    const float halfCylinder = 0.25f;

    const size_t ringCount = hemisphereSegments * 2 + 1;
    const size_t rowSize = radialSegments + 1;

    for (size_t i = 0; i <= ringCount; ++i) {
        float angle;
        float centerY;

        if (i <= hemisphereSegments) {
            angle =
                -Math::PI /
                2.0f +
                static_cast<float>(i) *
                (Math::PI / 2.0f / static_cast<float>(hemisphereSegments))
            ;

            centerY = -halfCylinder;
        }
        else {
            size_t segment = i - hemisphereSegments;

            angle =
                static_cast<float>(segment) *
                (Math::PI / 2.0f / static_cast<float>(hemisphereSegments))
            ;

            centerY = halfCylinder;
        }

        float ringRadius = radius * std::cos(angle);
        float y = centerY + radius * std::sin(angle);

        for (size_t j = 0; j <= radialSegments; ++j) {
            float u = static_cast<float>(j) / static_cast<float>(radialSegments);
            float v = static_cast<float>(i) / static_cast<float>(ringCount);

            float phi = u * 2.0f * Math::PI;

            float x = std::cos(phi);
            float z = std::sin(phi);

            Vec3 normal(
                std::cos(angle) * x,
                std::sin(angle),
                std::cos(angle) * z
            );

            data.vertices.push_back(Vertex(
                {ringRadius * x, y, ringRadius * z},
                normal,
                {u, v}
            ));
        }
    }

    for (size_t i = 0; i < ringCount; ++i) {
        for (size_t j = 0; j < radialSegments; ++j) {
            size_t a = i * rowSize + j;
            size_t b = a + rowSize;

            data.indices.push_back(static_cast<unsigned int>(a));
            data.indices.push_back(static_cast<unsigned int>(b));
            data.indices.push_back(static_cast<unsigned int>(a + 1));

            data.indices.push_back(static_cast<unsigned int>(b));
            data.indices.push_back(static_cast<unsigned int>(b + 1));
            data.indices.push_back(static_cast<unsigned int>(a + 1));
        }
    }

    return data;
}

MeshData prism() {
    MeshData data;

    const float halfHeight = 0.2886751346f;
    const float apexHeight = 0.5773502692f;

    const Vec3 a = Vec3(-0.5f, -halfHeight, -0.5f);
    const Vec3 b = Vec3( 0.5f, -halfHeight, -0.5f);
    const Vec3 c = Vec3( 0.0f,  apexHeight, -0.5f);

    const Vec3 d = Vec3(-0.5f, -halfHeight, 0.5f);
    const Vec3 e = Vec3( 0.5f, -halfHeight, 0.5f);
    const Vec3 f = Vec3( 0.0f,  apexHeight, 0.5f);

    addTriangle(
        data, a, c, b,
        {0.0f, 0.0f}, {0.5f, 1.0f}, {1.0f, 0.0f}
    );

    addTriangle(
        data, d, e, f,
        {0.0f, 0.0f}, {1.0f, 0.0f}, {0.5f, 1.0f}
    );

    addQuad(data, a, b, e, d);
    addQuad(data, a, d, f, c);
    addQuad(data, b, c, f, e);

    return data;
}

MeshData torus(size_t majorSegments, size_t minorSegments) {
    MeshData data;

    majorSegments = majorSegments < 3 ? 3 : majorSegments;
    minorSegments = minorSegments < 3 ? 3 : minorSegments;

    constexpr float majorRadius = 0.375f;
    constexpr float minorRadius = 0.125f;

    for (size_t i = 0; i <= majorSegments; ++i) {
        float u = static_cast<float>(i) / static_cast<float>(majorSegments);
        float theta = u * 2.0f * Math::PI;

        float cosTheta = std::cos(theta);
        float sinTheta = std::sin(theta);

        for (size_t j = 0; j <= minorSegments; ++j) {
            float v = static_cast<float>(j) / static_cast<float>(minorSegments);
            float phi = v * 2.0f * Math::PI;

            float cosPhi = std::cos(phi);
            float sinPhi = std::sin(phi);

            Vec3 normal(
                cosTheta * cosPhi,
                sinPhi,
                sinTheta * cosPhi
            );

            Vec3 position(
                (majorRadius + minorRadius * cosPhi) * cosTheta,
                minorRadius * sinPhi,
                (majorRadius + minorRadius * cosPhi) * sinTheta
            );

            data.vertices.push_back(Vertex(
                position,
                normal,
                {u, v}
            ));
        }
    }

    const size_t rowSize = minorSegments + 1;

    for (size_t i = 0; i < majorSegments; ++i) {
        for (size_t j = 0; j < minorSegments; ++j) {
            size_t a = i * rowSize + j;
            size_t b = (i + 1) * rowSize + j;

            size_t c = a + 1;
            size_t d = b + 1;

            data.indices.push_back(static_cast<unsigned int>(a));
            data.indices.push_back(static_cast<unsigned int>(c));
            data.indices.push_back(static_cast<unsigned int>(b));

            data.indices.push_back(static_cast<unsigned int>(b));
            data.indices.push_back(static_cast<unsigned int>(c));
            data.indices.push_back(static_cast<unsigned int>(d));
        }
    }

    return data;
}

MeshData pyramid() {
    MeshData data;

    const Vec3 a(-0.5f, -0.5f, -0.5f);
    const Vec3 b( 0.5f, -0.5f, -0.5f);
    const Vec3 c( 0.5f, -0.5f,  0.5f);
    const Vec3 d(-0.5f, -0.5f,  0.5f);
    const Vec3 apex(0.0f, 0.5f, 0.0f);

    addQuad(data, a, b, c, d);

    addTriangle(data,
        a, apex, b,
        Vec2(0.0f, 0.0f),
        Vec2(0.5f, 1.0f),
        Vec2(1.0f, 0.0f)
    );

    addTriangle(data,
        b, apex, c,
        Vec2(0.0f, 0.0f),
        Vec2(0.5f, 1.0f),
        Vec2(1.0f, 0.0f)
    );

    addTriangle(data,
        c, apex, d,
        Vec2(0.0f, 0.0f),
        Vec2(0.5f, 1.0f),
        Vec2(1.0f, 0.0f)
    );

    addTriangle(data,
        d, apex, a,
        Vec2(0.0f, 0.0f),
        Vec2(0.5f, 1.0f),
        Vec2(1.0f, 0.0f)
    );

    return data;
}

}
