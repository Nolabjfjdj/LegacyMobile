#include "LegacyMatrixAdapter.h"
#if defined(IOS_PORT)
#include "IOSMatrixSubmission.h"
#include "MetalClipSpace.h"
#endif

#include <stdexcept>

namespace ios_renderer {

MatrixMode LegacyMatrixAdapter::decodeMode(int mode) {
    switch (mode) {
        case 0: case 0x1700: return MatrixMode::ModelView;
        case 1: case 0x1701: case 0x0BA7: return MatrixMode::Projection;
        case 2: case 0x1702: case 0x0BA8: return MatrixMode::Texture;
        case 0x0BA6: return MatrixMode::ModelView;
        default: throw std::invalid_argument("Unsupported legacy matrix mode");
    }
}

void LegacyMatrixAdapter::MatrixMode(int mode) {
    stacks_.setMode(decodeMode(mode));
    matrixDirty_ = true;
    submitMatrices();
}

void LegacyMatrixAdapter::MatrixSetIdentity() {
    stacks_.loadIdentity();
    matrixDirty_ = true;
    submitMatrices();
}

void LegacyMatrixAdapter::MatrixTranslate(float x, float y, float z) {
    stacks_.translate(x, y, z);
    matrixDirty_ = true;
    submitMatrices();
}

void LegacyMatrixAdapter::MatrixRotate(float angleRadians, float x, float y, float z) {
    stacks_.rotate(angleRadians, x, y, z);
    matrixDirty_ = true;
    submitMatrices();
}

void LegacyMatrixAdapter::MatrixScale(float x, float y, float z) {
    stacks_.scale(x, y, z);
    matrixDirty_ = true;
    submitMatrices();
}

void LegacyMatrixAdapter::MatrixPerspective(float fovyDegrees, float aspect, float zNear, float zFar) {
    stacks_.perspective(fovyDegrees, aspect, zNear, zFar);
    matrixDirty_ = true;
    submitMatrices();
}

void LegacyMatrixAdapter::MatrixOrthogonal(float left, float right, float bottom, float top,
                                           float zNear, float zFar) {
    stacks_.orthographic(left, right, bottom, top, zNear, zFar);
    matrixDirty_ = true;
    submitMatrices();
}

void LegacyMatrixAdapter::MatrixPop() {
    if (stacks_.pop()) {
        matrixDirty_ = true;
        submitMatrices();
    }
}

void LegacyMatrixAdapter::MatrixPush() {
    stacks_.push();
    submitMatrices();
}

void LegacyMatrixAdapter::MatrixMult(float* matrix16) {
    stacks_.multiply(matrix16);
    matrixDirty_ = true;
    submitMatrices();
}

const float* LegacyMatrixAdapter::MatrixGet(int mode) const {
    return stacks_.get(decodeMode(mode)).data();
}

void LegacyMatrixAdapter::Set_matrixDirty() {
    matrixDirty_ = true;
}

bool LegacyMatrixAdapter::matrixDirty() const { return matrixDirty_; }
const MatrixStacks& LegacyMatrixAdapter::stacks() const { return stacks_; }

void LegacyMatrixAdapter::submitMatrices() const {
#if defined(IOS_PORT)
    const Matrix4 metalProjection =
        toMetalClipSpace(stacks_.get(MatrixMode::Projection));
    LegacyMobileSubmitMatrices(
        stacks_.get(MatrixMode::ModelView).data(),
        metalProjection.data());
#endif
}

}
