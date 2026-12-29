#include "scene/components/CameraComponent.h"
#include "scene/GameObject.h"
#include <glm/gtc/matrix_transform.hpp>

namespace eng
{
	void CameraComponent::Update(float deltaTime)
	{

	}

	glm::mat4 CameraComponent::GetViewMatrix() const
	{
		glm::mat4 mat = glm::mat4(1.0f);
		// transform order for camera starts with rotation
		mat = glm::mat4_cast(m_owner->GetRotation());

		// then translation
		mat[3] = glm::vec4(m_owner->GetPosition(), 1.0f);

		if (m_owner->GetParent())
		{
			mat = m_owner->GetParent()->GetWorldTransform() * mat;
		}

		// invert the matrix
		return glm::inverse(mat);
	}

	glm::mat4 CameraComponent::GetProjectionMatrix(float aspect) const
	{
		return glm::perspective(glm::radians(m_fov), aspect, m_nearPlane, m_farPlane);
	}

	void CameraComponent::SetFov(float fov)
	{ 
		m_fov = fov;
	}

	float CameraComponent::GetFov() const
	{ 
		return m_fov;
	}
}