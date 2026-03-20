
#include <camera.h>

Camera::Camera(void) : position(0.0, 0.0, 0.0), forwardVector(0.0, 0.0, 100.0), upVector(0.0, 1.0, 0.0)
, nearPlane(1), farPlane(1000), fieldOfView(60), aspectRatio(1.0)
{
    viewMat = glm::lookAt(position, forwardVector, upVector);
    float top = tan((fieldOfView / 2.0) * (glm::pi<float>() / 180.0)) * nearPlane;
    float right = top * aspectRatio;
    projMat = glm::perspective(fieldOfView, aspectRatio, nearPlane, farPlane);
    orientation_ = glm::quat();
}

Camera::~Camera(void) {
}

int Camera::Roll(float angleDeg) {
    float angleRad = angleDeg * (glm::pi<float>() / 180.0f);
    glm::quat rotation = glm::angleAxis(angleRad, GetForward());
    orientation_ = rotation * orientation_;
    orientation_ = glm::normalize(orientation_);
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return 0;
}

int Camera::Pitch(float angleDeg) {
    float angleRad = angleDeg * (glm::pi<float>() / 180.0f);
    glm::quat rotation = glm::angleAxis(angleRad, GetSide());
    orientation_ = rotation * orientation_;
    orientation_ = glm::normalize(orientation_);
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return 0;
}

int Camera::Yaw(float angleDeg) {
    float angleRad = angleDeg * (glm::pi<float>() / 180.0f);
    glm::quat rotation = glm::angleAxis(angleRad, GetUp());
    orientation_ = rotation * orientation_;
    orientation_ = glm::normalize(orientation_);
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return 0;
}

glm::vec3 Camera::MoveForward(float numUnits) {
    position += GetForward() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return position;
}

glm::vec3 Camera::MoveBackward(float numUnits) {
    position -= GetForward() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return position;
}

glm::vec3 Camera::MoveUp(float numUnits) {
    position += GetUp() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return position;
}

glm::vec3 Camera::MoveDown(float numUnits) {
    position -= GetUp() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return position;
}

glm::vec3 Camera::MoveRight(float numUnits) {
    position += GetSide() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return position;
}

glm::vec3 Camera::moveLeft(float numUnits) {
    position -= GetSide() * numUnits;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return position;
}

void Camera::ZoomIn(float zoom) {
    fieldOfView -= zoom;
    if (fieldOfView < 10.0f) fieldOfView = 10.0f;
    projMat = glm::perspective(fieldOfView, aspectRatio, nearPlane, farPlane);
}

void Camera::ZoomOut(float zoom) {
    fieldOfView += zoom;
    if (fieldOfView > 120.0f) fieldOfView = 120.0f;
    projMat = glm::perspective(fieldOfView, aspectRatio, nearPlane, farPlane);
}

glm::vec3 Camera::GetPosition(void) {
    return position;
}

glm::vec3 Camera::GetLookAtPoint(void) {
    return (position + GetForward());
}

glm::vec3 Camera::GetForward(void) const {
    return forwardVector * orientation_;
}

glm::vec3 Camera::GetSide(void) const {
    glm::vec3 current_side = glm::cross(GetForward(), GetUp());
    current_side = glm::normalize(current_side);
    return current_side;
}

glm::vec3 Camera::GetUp(void) const {
    return upVector * orientation_;
}

glm::mat4 Camera::GetViewMatrix(glm::mat4* viewMatrix) {
    glm::mat4 m = glm::lookAt(position, GetLookAtPoint(), GetUp());
    if (viewMatrix != nullptr) *viewMatrix = m;
    return m;
}

void Camera::SetCamera(glm::vec3 position, glm::vec3 lookAtPoint, glm::vec3 upVector) {
    this->position = position;
    this->forwardVector = glm::normalize(lookAtPoint - position);
    this->upVector = glm::normalize(upVector);
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
}

int Camera::ChangeForwardVector(float x, float y, float z) {
    forwardVector.x = x;
    forwardVector.y = y;
    forwardVector.z = z;
    viewMat = glm::lookAt(position, position + forwardVector, upVector);
    return 0;
}

int Camera::SetPerspectiveView(float fieldOfView, float aspectRatio, float nearPlane, float farPlane) {
    this->fieldOfView = fieldOfView;
    this->aspectRatio = aspectRatio;
    this->nearPlane = nearPlane;
    this->farPlane = farPlane;
    projMat = glm::perspective(fieldOfView, aspectRatio, nearPlane, farPlane);
    return 0;
}

glm::mat4 Camera::GetProjectionMatrix(glm::mat4* projMatrix) {
    glm::mat4 m = glm::perspective(fieldOfView / 2, aspectRatio, nearPlane, farPlane);
    if (projMatrix != nullptr) *projMatrix = m;
    return m;
}
