#include "Player.h"
#include "Utils.h"
#include <raymath.h>

Player::Player(const std::string& texturePath, Vector2 startPos, float scale) {
	position = startPos;
	spritesheet = LoadGameTexture(texturePath);
	SetTextureFilter(spritesheet, TEXTURE_FILTER_POINT);

	frameWidth = spritesheet.width / 6.0f;
	frameHeight = spritesheet.height / 4.0f;
	width = frameWidth * scale;
	height = frameHeight * scale;
}

Rectangle Player::GetCollider() const {
	return { position.x + width * 0.28f, position.y + height - 22.0f, width * 0.44f, 22.0f };
}

void Player::Update(float dt, const std::vector<Rectangle>& colliders) {
	//Movement vector
	Vector2 move = { 0,0 };
	//Input handling
	if (IsKeyDown(KEY_W)) { move.y -= 1; dir = 0; }
	if (IsKeyDown(KEY_S)) { move.y += 1; dir = 2; }
	if (IsKeyDown(KEY_A)) { move.x -= 1; dir = 3; }
	if (IsKeyDown(KEY_D)) { move.x += 1; dir = 1; }

	if (move.x != 0 || move.y != 0) {
		move = Vector2Normalize(move);
		//Old position x
		float oldX = position.x;
		position.x += move.x * speed * dt;
		//Checking for collisions if colliding then moving back with the opp vector
		for (const auto& col : colliders)
			if (CheckCollisionRecs(GetCollider(), col)) position.x = oldX;

		//Old position y
		float oldY = position.y;
		position.y += move.y * speed * dt;
		//Same thing
		for (const auto& col : colliders)
			if (CheckCollisionRecs(GetCollider(), col)) position.y = oldY;

		//Frame Animations
		frameCounter += dt * 10.0f;
		if (frameCounter >= 1.0f) {
			currentColumn++;
			if (currentColumn >= 6) {
				currentColumn = 1;
			}
			frameCounter = 0.0f;
		}
	}
	else {
		currentColumn = 0; // Frame 0 = Idle Frame
	}
}

void Player::Draw() const {
	Rectangle src = { currentColumn * frameWidth, dir * frameHeight, frameWidth, frameHeight };
	Rectangle dst = { position.x, position.y, width, height };
	DrawTexturePro(spritesheet, src, dst, { 0,0 }, 0, WHITE);
}

void Player::Unload() {
	UnloadTexture(spritesheet);
}