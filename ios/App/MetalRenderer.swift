import Foundation
import Metal
import MetalKit
import simd

private struct LegacyMatrixUniforms {
    var modelView: simd_float4x4
    var projection: simd_float4x4
}

private struct LegacyVertexGPU {
    var px: Float
    var py: Float
    var pz: Float
    var u: Float
    var v: Float
    var r: Float
    var g: Float
    var b: Float
    var a: Float
    var nx: Float
    var ny: Float
    var nz: Float
}

final class MetalRenderer: NSObject, MTKViewDelegate {
    private static let legacyVertexStride = 48

    private struct SubmittedBatch {
        let buffer: MTLBuffer
        let primitive: MTLPrimitiveType
        let vertexCount: Int
    }

    private var device: MTLDevice?
    private var commandQueue: MTLCommandQueue?
    private var pipeline: MTLRenderPipelineState?
    private var modelViewMatrix = MetalRenderer.matrixIdentity
    private var projectionMatrix = MetalRenderer.matrixIdentity
    private let submissionLock = NSLock()
    private var submittedBatches: [SubmittedBatch] = []

    func configure(_ view: MTKView) {
        guard let device = view.device,
              let library = device.makeDefaultLibrary(),
              let vertexFunction = library.makeFunction(name: "vertex_main"),
              let fragmentFunction = library.makeFunction(name: "fragment_main"),
              let commandQueue = device.makeCommandQueue() else {
            return
        }
        self.device = device
        self.commandQueue = commandQueue
        LegacyEngineBridge.setMatrixHandler { [weak self] modelView, projection in
            guard let self else { return }
            self.updateMatrices(modelView, projection)
        }
        LegacyEngineBridge.setRenderBatchHandler { [weak self] data, primitive in
            guard let self else {
                return false
            }
            return self.submitLegacyVertices(data, primitive: primitive)
        }

        let descriptor = MTLRenderPipelineDescriptor()
        descriptor.label = "LegacyMobile legacy vertex renderer"
        descriptor.vertexFunction = vertexFunction
        descriptor.fragmentFunction = fragmentFunction
        descriptor.colorAttachments[0].pixelFormat = view.colorPixelFormat

        do {
            pipeline = try device.makeRenderPipelineState(descriptor: descriptor)
        } catch {
            pipeline = nil
            return
        }

    }

    @discardableResult
    func submitLegacyVertices(_ data: Data, primitive: LegacyPrimitiveType) -> Bool {
        guard let device,
              MemoryLayout<LegacyVertexGPU>.stride == Self.legacyVertexStride else {
            return false
        }

        var preparedPrimitive = primitive
        guard let prepared = LegacyEngineBridge.prepareLegacyVertexData(
            data,
            primitive: primitive,
            preparedPrimitive: &preparedPrimitive
        ) else {
            return false
        }

        let length = prepared.count
        guard length > 0,
              length % Self.legacyVertexStride == 0,
              let buffer = prepared.withUnsafeBytes({ rawBuffer -> MTLBuffer? in
                  guard let baseAddress = rawBuffer.baseAddress else {
                      return nil
                  }
                  return device.makeBuffer(
                      bytes: baseAddress,
                      length: length,
                      options: .storageModeShared
                  )
              }) else {
            return false
        }

        let metalPrimitive: MTLPrimitiveType
        switch preparedPrimitive {
        case .triangleList:
            metalPrimitive = .triangle
        case .triangleStrip:
            metalPrimitive = .triangleStrip
        case .lineList:
            metalPrimitive = .line
        case .lineStrip:
            metalPrimitive = .lineStrip
        case .triangleFan, .quadList:
            return false
        @unknown default:
            return false
        }

        submissionLock.lock()
        submittedBatches.append(SubmittedBatch(
            buffer: buffer,
            primitive: metalPrimitive,
            vertexCount: length / Self.legacyVertexStride
        ))
        submissionLock.unlock()
        return true
    }

    func clearSubmittedLegacyVertices() {
        submissionLock.lock()
        submittedBatches.removeAll(keepingCapacity: true)
        submissionLock.unlock()
    }

    func mtkView(_ view: MTKView, drawableSizeWillChange size: CGSize) {}

    func draw(in view: MTKView) {
        guard let pipeline,
              let pass = view.currentRenderPassDescriptor,
              let drawable = view.currentDrawable,
              let commandBuffer = commandQueue?.makeCommandBuffer(),
              let encoder = commandBuffer.makeRenderCommandEncoder(descriptor: pass) else {
            return
        }

        encoder.setRenderPipelineState(pipeline)
        submissionLock.lock()
        let modelView = modelViewMatrix
        let projection = projectionMatrix
        let batches = submittedBatches
        submittedBatches.removeAll(keepingCapacity: true)
        submissionLock.unlock()
        var uniforms = LegacyMatrixUniforms(modelView: modelView, projection: projection)
        encoder.setVertexBytes(&uniforms, length: MemoryLayout<LegacyMatrixUniforms>.stride, index: 1)
        if !batches.isEmpty {
            for batch in batches where batch.vertexCount > 0 {
                encoder.setVertexBuffer(batch.buffer, offset: 0, index: 0)
                encoder.drawPrimitives(
                    type: batch.primitive,
                    vertexStart: 0,
                    vertexCount: batch.vertexCount
                )
            }
        }
        encoder.endEncoding()
        commandBuffer.present(drawable)
        commandBuffer.commit()
    }


    private func updateMatrices(_ modelView: Data, _ projection: Data) {
        guard modelView.count == 16 * MemoryLayout<Float>.size,
              projection.count == 16 * MemoryLayout<Float>.size else {
            return
        }
        let nextModelView = Self.matrix(from: modelView)
        let nextProjection = Self.matrix(from: projection)
        submissionLock.lock()
        modelViewMatrix = nextModelView
        projectionMatrix = nextProjection
        submissionLock.unlock()
    }

    private static func matrix(from data: Data) -> simd_float4x4 {
        let values = data.withUnsafeBytes { rawBuffer in
            Array(rawBuffer.bindMemory(to: Float.self))
        }
        return simd_float4x4(columns: (
            SIMD4<Float>(values[0], values[1], values[2], values[3]),
            SIMD4<Float>(values[4], values[5], values[6], values[7]),
            SIMD4<Float>(values[8], values[9], values[10], values[11]),
            SIMD4<Float>(values[12], values[13], values[14], values[15])
        ))
    }

    private static let matrixIdentity = matrix_identity_float4x4

}
