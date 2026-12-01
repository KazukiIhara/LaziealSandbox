#pragma once

#include <LGF/LGF.h>
#include <filesystem>

class LevelEditorDemoScene {
public:
	explicit LevelEditorDemoScene(const std::filesystem::path& fileName = {});

	void Update();
	void Draw();

private:
	void LoadLevel(const std::filesystem::path& fileName);

	LGF::DebugCamera3D camera_;
	LGF::DirectionalLight directionalLight_;
	LGF::Ground3D ground_;
	LGF::Font2D font_;
	LGF::LevelIoResult levelResult_;
	std::filesystem::path levelFile_;
};
