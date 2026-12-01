#pragma once

#include <LGF/GameObject.h>

class SlimeAI : public LGF::NativeScript {
public:
	void Initialize(const LGF::NativeScriptContext& context) override;
	void Start(const LGF::NativeScriptContext& context) override;
	void Update(const LGF::NativeScriptContext& context, float deltaTime) override;
	void OnCollisionEnter(const LGF::NativeScriptContext& context, const LGF::Collision::ColliderCollision& collision) override;
	void OnCollisionStay(const LGF::NativeScriptContext& context, const LGF::Collision::ColliderCollision& collision) override;
	void OnCollisionExit(const LGF::NativeScriptContext& context, const LGF::Collision::ColliderCollision& collision) override;

private:
	void SetSensorColor(const LGF::NativeScriptContext& context, const LGF::Collision::ColliderCollision& collision,
		const LGF::Vector4& color) const;

	float startX_{};
	float targetX_{};
	float elapsed_{};
	LGF::Vector4 color_ = LGF::Color::White;
};
