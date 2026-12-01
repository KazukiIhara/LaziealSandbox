#include "SlimeAI.h"

#include <LGF/Math/MathConstants.h>

#include <cmath>

using namespace LGF;

namespace {

	constexpr float kMoveSpeed = 2.0f;

}

void SlimeAI::Initialize(const NativeScriptContext& context) {
	GameObject* object = context.GetObject();
	if (const auto* transform = object->GetComponent<Transform3D>()) {
		startX_ = transform->translation.x;
		targetX_ = startX_;
	}
	if (const auto* renderer = object->GetComponent<PrimitiveRenderer3D>()) {
		color_ = renderer->color;
	}
}

void SlimeAI::Start(const NativeScriptContext& context) {
	const GameObject* sensor = context.world.Find("ScriptSensor");
	if (const auto* transform = sensor ? sensor->GetComponent<Transform3D>() : nullptr) {
		targetX_ = transform->translation.x;
	}
}

void SlimeAI::Update(const NativeScriptContext& context, float deltaTime) {
	auto* transform = context.GetObject()->GetComponent<Transform3D>();
	const float distance = std::abs(targetX_ - startX_);
	if (!transform || distance <= Math::EPSILON) {
		return;
	}
	elapsed_ += deltaTime;
	const float cycle = std::fmod(elapsed_ * kMoveSpeed / distance, 2.0f);
	const float progress = cycle <= 1.0f ? cycle : 2.0f - cycle;
	transform->translation.x = std::lerp(startX_, targetX_, progress);
}

void SlimeAI::OnCollisionEnter(const NativeScriptContext& context, const Collision::ColliderCollision& collision) {
	SetSensorColor(context, collision, Color::Yellow);
}

void SlimeAI::OnCollisionStay(const NativeScriptContext& context, const Collision::ColliderCollision& collision) {
	SetSensorColor(context, collision, Color::Orange);
}

void SlimeAI::OnCollisionExit(const NativeScriptContext& context, const Collision::ColliderCollision& collision) {
	SetSensorColor(context, collision, color_);
}

void SlimeAI::SetSensorColor(const NativeScriptContext& context, const Collision::ColliderCollision& collision,
	const Vector4& color) const {
	if (collision.tag == "ScriptSensor") {
		if (auto* renderer = context.GetObject()->GetComponent<PrimitiveRenderer3D>()) {
			renderer->color = color;
		}
	}
}
