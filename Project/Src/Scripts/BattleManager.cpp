#include "BattleManager.h"

#include <LGF/GameObject.h>
#include <LGF/Graphics/Circle2D.h>
#include <LGF/Input.h>

using namespace LGF;

void BattleManager::Update(const NativeScriptContext& context, float) {
	if (Key::Num1.Trigger()) {
		context.RequestLevelChange("Level1.json");
	} else if (Key::Num2.Trigger()) {
		context.RequestLevelChange("Level2D.level.json");
	} else if (Key::Num3.Trigger()) {
		context.RequestLevelChange("NativeScriptDemo.level.json");
	} else if (Key::R.Trigger()) {
		context.RequestLevelReload();
	}
	DrawDemo(context.world);
}

void BattleManager::DrawDemo(const GameObjectWorld& world) const {
	if (world.Find("Box01") || world.Find("ScriptSensor")) {
		ground_.Draw(
			Math::MakeTranslateMatrix({ 0.0f, -0.55f, 0.0f }),
			Material3D{
				.color = { 0.16f, 0.21f, 0.28f, 1.0f },
				.roughness = 0.9f,
			});
	} else {
		for (const char* id : { "CenterPivot", "BottomPivot" }) {
			const GameObject* object = world.Find(id);
			const Transform2D* transform = object ? object->GetComponent<Transform2D>() : nullptr;
			if (transform) {
				Circle2D{ transform->translation, 5.0f }.Draw(Color::Gold);
			}
		}
	}
	font_.Draw("1: 3D   2: 2D   3: NativeScript   Arrow keys: orbit   Q / E: distance   R: reload", { 20.0f, 50.0f });
}
