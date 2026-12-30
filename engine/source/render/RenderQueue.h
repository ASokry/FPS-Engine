#pragma once
#include "Common.h"
#include "glm/mat4x4.hpp"
#include <memory>
#include <vector>

namespace eng
{
	class Mesh;
	class Material;
	class GraphicsAPI;
	class Texture;
	class ShaderProgram;

	struct RenderCommand
	{
		Mesh* mesh = nullptr;
		Material* material = nullptr;
		glm::mat4 modelMatrix; // stores world transform for each object
		const std::vector<glm::mat4>* jointMatrices = nullptr; // only for meshes with a skeleton
	};

	struct RenderCommand2D
	{
		glm::mat4 modelMatrix;
		Texture* texture = nullptr;
		glm::vec4 color;
		glm::vec2 size;
		glm::vec2 lowerLeftUV;
		glm::vec2 upperRightUV;
		glm::vec2 pivot;
	};

	struct RenderCommandUI
	{
		Mesh* mesh;
		ShaderProgram* shaderProgram;
		size_t screenWidth;
		size_t screenHeight;
		std::vector<UIBatch> batches;
	};

	class RenderQueue
	{
	public:
		void Init();
		void Shutdown();

		void Submit(const RenderCommand& command);
		void Submit(const RenderCommand2D& command);
		void Submit(const RenderCommandUI& command);
		void Draw(GraphicsAPI& graphicsAPI, const CameraData& cameraData, const std::vector<LightData>& lights);

	private:
		std::vector<RenderCommand> m_commands;
		std::vector<RenderCommand2D> m_commands2D;
		std::vector<RenderCommandUI> m_commandsUI;
		std::shared_ptr<Mesh> m_mesh2D;
	};
}