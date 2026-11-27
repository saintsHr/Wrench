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

#pragma once

#include "wrench/utils/vector/quaternion.hpp"
#include "wrench/utils/vector/vec3.hpp"
#include <wrench/utils/vector/mat4.hpp>

namespace Wrench {

enum class TransformSpace {
    Local, World
};

enum class TransformOrder {
    XYZ, XZY,
    YXZ, YZX,
    ZXY, ZYX
};

struct TransformOptions {
    TransformOrder order = TransformOrder::XYZ;
    TransformSpace x = TransformSpace::Local;
    TransformSpace y = TransformSpace::Local;
    TransformSpace z = TransformSpace::Local;
};

class Transform {
public:
	Transform() :
		position(0.0f, 0.0f, 0.0f),
		rotation(0.0f, 0.0f, 0.0f, 1.0f),
		scale(1.0f, 1.0f, 1.0f)
	{}

	Vec3 position;
	Quaternion rotation;
	Vec3 scale;

	Mat4 toMat4() const {
		Mat4 result = Mat4::identity();

		result = (
			Mat4::translate(position) * rotation.toMat4() * Mat4::scale(scale)
		);

		return result;
	}

	void rotateBy(
        const Vec3& deltaRotation,
        const TransformOptions& options = TransformOptions()
	) {
        struct AxisRotation {
            Quaternion rotation;
            TransformSpace space;
        };

        AxisRotation axes[3] = {
            {
                Quaternion::fromAxisAngle(
                    Vec3(1,0,0),
                    deltaRotation.x
                ),
                options.x
            },
            {
                Quaternion::fromAxisAngle(
                    Vec3(0,1,0),
                    deltaRotation.y
                ),
                options.y
            },
            {
                Quaternion::fromAxisAngle(
                    Vec3(0,0,1),
                    deltaRotation.z
                ),
                options.z
            }
        };

        auto applyRotation = [&](const AxisRotation& axis) {
            applyQuaternion(axis.rotation, axis.space);
        };

        switch (options.order) {
            case TransformOrder::XYZ: {
                applyRotation(axes[0]);
                applyRotation(axes[1]);
                applyRotation(axes[2]);
                break;
            }
            case TransformOrder::XZY: {
                applyRotation(axes[0]);
                applyRotation(axes[2]);
                applyRotation(axes[1]);
                break;
            }
            case TransformOrder::YXZ: {
                applyRotation(axes[1]);
                applyRotation(axes[0]);
                applyRotation(axes[2]);
                break;
            }
            case TransformOrder::YZX: {
                applyRotation(axes[1]);
                applyRotation(axes[2]);
                applyRotation(axes[0]);
                break;
            }
            case TransformOrder::ZXY: {
                applyRotation(axes[2]);
                applyRotation(axes[0]);
                applyRotation(axes[1]);
                break;
            }
            case TransformOrder::ZYX: {
                applyRotation(axes[2]);
                applyRotation(axes[1]);
                applyRotation(axes[0]);
                break;
            }
        }

        rotation.normalize();
	}

	void moveBy(
        const Vec3& deltaPosition,
        const TransformOptions& options = TransformOptions()
	) {
        Vec3 localPart(
            options.x == TransformSpace::Local ? deltaPosition.x : 0.0f,
            options.y == TransformSpace::Local ? deltaPosition.y : 0.0f,
            options.z == TransformSpace::Local ? deltaPosition.z : 0.0f
        );

        Vec3 worldPart(
            options.x == TransformSpace::World ? deltaPosition.x : 0.0f,
            options.y == TransformSpace::World ? deltaPosition.y : 0.0f,
            options.z == TransformSpace::World ? deltaPosition.z : 0.0f
        );

        position = position + (rotation * localPart) + worldPart;
	}

	void scaleBy(
	    const Vec3& deltaScale,
		const TransformOptions& options = TransformOptions()
	) {
    	(void)options;
        scale = scale * deltaScale;
	}

	void setRotation(
        const Vec3& newRotation,
        const TransformOptions& options = TransformOptions()
	) {
        rotation = Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
        rotateBy(newRotation, options);
	}

	void setPosition(
        const Vec3& newPosition,
        const TransformOptions& options = TransformOptions()
	) {
        (void)options;
        position = newPosition;
	}

	void setScale(
        const Vec3& newScale,
        const TransformOptions& options = TransformOptions()
	) {
        (void)options;
        scale = newScale;
	}

	Vec3 forward() const {
	    return rotation * Vec3(0, 0, -1);
	}

	Vec3 right() const {
	    return rotation * Vec3(1, 0, 0);
	}

	Vec3 up() const {
	    return rotation * Vec3(0, 1, 0);
	}

	void lookAt(const Vec3& target) {
	    Vec3 direction = target - position;

	    rotation = Quaternion::lookRotation(
	        direction,
	        Vec3(0,1,0)
	    );
	}

protected:

private:
    void applyQuaternion(
        const Quaternion& deltaRotation,
        TransformSpace space
    ) {
        switch (space) {
            case TransformSpace::Local: {
                rotation = rotation * deltaRotation;
                break;
            }
            case TransformSpace::World: {
                rotation = deltaRotation * rotation;
                break;
            }
        }

        rotation.normalize();
    }
};

}
