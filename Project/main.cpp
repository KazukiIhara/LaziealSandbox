#include <LGF/LGF.h>

#include "Scripts/BattleManager.h"
#include "Scripts/SlimeAI.h"

using namespace LGF;

void Main() {
	RegisterNativeScript<SlimeAI>("SlimeAI");
	RegisterNativeScript<BattleManager>("BattleManager");

	LevelPlayer player("Level1.json");

	while (System::Update()) {
		player.Update();
		player.Draw();
	}
}
