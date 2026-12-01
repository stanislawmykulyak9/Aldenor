#pragma once

#include "Character.h"
#include <string>

class Npc : public Character {
public:
	Npc(
		const char* texturePath,
		Vector2 startpos,
		float drawWidth,
		float drawHeight,
		const std::string& npcName
	);

	void Draw() const override;
	Rectangle GetCollider() const override;
	float GetSortY() const override;
	void Unload() override;

	const std::string& GetName() const;

private:
	Texture2D texture = { 0 };
	float width = 0.0f;
	float height = 0.0f;
	std::string name;
};