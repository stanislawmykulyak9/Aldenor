#include "WorldObject.h"

WorldObject::WorldObject(
	const char* texturePath,
	int w, int h,
	Vector2 pos,
	float sortY,
	Rectangle col,
	int frames,
	float animSpeed
) {
	//loading the texture
	texture = LoadTexture(texturePath);

	//those crisp edges on pixel art without smoothing when scaling
	SetTextureFilter(texture, TEXTURE_FILTER_POINT);

	width = w;
	height = h;
	position = pos;
	sortOffsetY = sortY;
	collider = col;
	hasCollision = (col.width > 0.0f && col.height > 0.0f);

	//if an object has more than 1 frame it automatically becomes animated
	if (frames > 1) {
		isAnimated = true;
		frameCount = frames;
		frameTime = animSpeed;
	}
}

//update func
void WorldObject::Update(float dt) {
	//If object isnt active or animated no update
	if (!active || !isAnimated) return;

	//we add time that has passed to the timer
	timer += dt;

	//if the timer hits the time a frame needs to be on screen it switches to the next one
	if (timer >= frameTime) {
		//we reset the timer
		timer -= frameTime;

		//this switches to the next frame and if the currentframe > frameCount then it goes back to 0
		currentframe = (currentframe + 1) % frameCount;
	}
}

void WorldObject::Draw() const {
	if (!active || texture.id == 0) return;

	Rectangle src;

	// 1st case: if its animated we take the current frame that needs to be drawn from the spritesheet
	if (isAnimated) {
		float frameWidth = (float)texture.width / (float)frameCount;
		src = { currentframe * frameWidth, 0.0f, frameWidth, (float)texture.height };
	}
	// 2nd case we just draw the 1 frame we have
	else {
		src = { 0.0f, 0.0f, (float)texture.width, (float)texture.height };
	}

	Rectangle dst = { position.x, position.y, (float)width, (float)height };
	DrawTexturePro(texture, src, dst, { 0.0f, 0.0f }, 0, WHITE);
}

float WorldObject::GetSortY() const {
	return position.y + sortOffsetY;
}

//We return the collider of the object
Rectangle WorldObject::GetCollider() const {
	return {
		position.x + collider.x,
		position.y + collider.y,
		collider.width,
		collider.height
	};
}

void WorldObject::Unload() {
	if (texture.id > 0) {
		UnloadTexture(texture);
	}
}