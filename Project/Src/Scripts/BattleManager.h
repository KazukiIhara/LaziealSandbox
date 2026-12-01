#pragma once

#include <LGF/NativeScript.h>
#include <LGF/Graphics/Font2D.h>
#include <LGF/Graphics/Ground3D.h>

class BattleManager : public LGF::NativeScript {
public:
	void Update(const LGF::NativeScriptContext& context, float deltaTime) override;

private:
	void DrawDemo(const LGF::GameObjectWorld& world) const;

	LGF::Ground3D ground_{ 18.0f, 18.0f };
	LGF::Font2D font_{ "Assets/Fonts/NotoSansJP/NotoSansJP-wght.ttf", 18u };
};
