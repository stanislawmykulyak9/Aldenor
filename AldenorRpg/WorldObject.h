#pragma once
#include "raylib.h"
#include "Entity.h"
#include <string>

class WorldObject : public Entity {
public:
	Texture2D texture = { 0 };
	int width = 0;
	int height = 0;
	float sortOffsetY = 0;
	Rectangle collider = { 0.0f, 0.0f, 0.0f, 0.0f };

	//Animation components
	bool isAnimated = false;
	int frameCount = 1;
	int currentframe = 0;
	float frameTime = 0.0f;
	float timer = 0.0f;

	WorldObject(
		const char* texturePath,
		int w, int h,
		Vector2 pos,
		float sortY,
		Rectangle col = { 0.0f, 0.0f, 0.0f, 0.0f },
		int frames = 1,
		float animSpeed = 0.2f
	);

	void Update(float dt);
	void Draw() const override;
	float GetSortY() const override;
	Rectangle GetCollider() const override;
	void Unload() override;
};