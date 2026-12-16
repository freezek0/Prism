#pragma once

#include <engine/matrix.hpp>
#include <engine/quaternion.hpp>

#include <engine/object/component/component.hpp>
#include <engine/object/component/transform.hpp>

namespace core {
    namespace object {
        namespace component {
            class Camera : public component::Component
            {
                private:
                    Matrix4x4 projectionMatrix;
                    Matrix4x4 viewMatrix;

                    Vector3 oldPosition;
                    Quaternion oldRotation;

                public:
                    Camera(float fov, float aspect, float near, float far) {
                        projectionMatrix = Matrix4x4::createPerspectiveMatrix(fov, aspect, near, far);
                        viewMatrix = Matrix4x4();
                        oldPosition.x = NAN;
                    }


                    void getMatrix(Matrix4x4* out) {
                        if (
                            transform->position.x != oldPosition.x ||
                            transform->position.y != oldPosition.y ||
                            transform->position.z != oldPosition.z ||

                            transform->rotation.x != oldRotation.x ||
                            transform->rotation.y != oldRotation.y ||
                            transform->rotation.z != oldRotation.z ||
                            transform->rotation.w != oldRotation.w
                        ) {
                            oldPosition = transform->position;
                            oldRotation = transform->rotation;
                            viewMatrix = Matrix4x4::createPositionMatrix(transform->position * -1.0f) * Matrix4x4::createRotationMatrix(transform->rotation.conjugate());
                        }

                        *out = (viewMatrix * projectionMatrix);
                    }
            };
        }
    }
}