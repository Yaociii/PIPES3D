#include "raylib.h"
#include "raymath.h"

int main() {
	int screenWidth = 1250;
	int screenHeight = 800;

	InitWindow(screenWidth, screenHeight, "mygame");

	//camera
	Camera3D camera = { 0 };
	camera.fovy = 45.0f;
	camera.target = { 0.0f,0.0f,0.0f };
	camera.position = { 10.0f,15.0f,10.0f };
	camera.up = { 0.0f,1.0f,0.0f };
	camera.projection = CAMERA_PERSPECTIVE;

	//cube
	Vector3 cubeposition = { 0.0f,1.0f,0.0f };
	Vector3 cubesize = { 2.0f,2.0f,2.0f };

	//ray
	Ray ray = { 0 };
	RayCollision collision = { 0 };

	float movespeed = 0.08f;

	SetTargetFPS(60);

	while (!WindowShouldClose()) {
		Vector3 moveDir = { 0 };
		if (IsKeyDown(KEY_W)) moveDir.z += 1.0f;
		if (IsKeyDown(KEY_S)) moveDir.z -= 1.0f;
		if (IsKeyDown(KEY_A)) moveDir.x += -1.0f;
		if (IsKeyDown(KEY_D)) moveDir.x += 1.0f;
		if (Vector3Length(moveDir) > 0.001f)
			moveDir = Vector3Normalize(moveDir);

		Vector3 forward = Vector3Subtract(camera.target, camera.position);
		// 删掉上下高度，只保留水平前后
		forward = Vector3Normalize(forward); // 固定为单位长度，速度不会忽快忽慢

		camera.position = Vector3Add(camera.position, Vector3Scale(forward, movespeed * moveDir.z));
		camera.target = Vector3Add(camera.target, Vector3Scale(forward, movespeed * moveDir.z));
		Vector3 right = Vector3CrossProduct(forward, camera.up);
		camera.position = Vector3Add(camera.position, Vector3Scale(right, movespeed * moveDir.x));
		camera.target = Vector3Add(camera.target, Vector3Scale(right, movespeed * moveDir.x));

		//delter
		if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
			Vector2 mouseDelta = GetMouseDelta();
			float sens = 0.003f;


			Vector3 forward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));

			Vector3 right = Vector3Normalize(Vector3CrossProduct(forward, { 0, 1, 0 }));


			camera.target = Vector3RotateByAxisAngle(
				Vector3Subtract(camera.target, camera.position),{0, 1, 0},-mouseDelta.x * sens);
			camera.target = Vector3Add(camera.target, camera.position);


			Vector3 lookVec = Vector3Subtract(camera.target, camera.position);
			lookVec = Vector3RotateByAxisAngle(lookVec, right, -mouseDelta.y * sens);
			camera.target = Vector3Add(camera.position, lookVec);
		}

		//鼠标缩放
		float wheel = GetMouseWheelMove();
		Vector3 dir = Vector3Subtract(camera.target, camera.position);
		float zoomSpeed = 0.1f;


		if (wheel != 0)
		{
			dir = Vector3Scale(dir, 1.0f - wheel * zoomSpeed);
			camera.position = Vector3Add(camera.target, dir);
		}

		BeginDrawing();
		ClearBackground(SKYBLUE);

		// 开启3D绘制模式
		BeginMode3D(camera);

		// 核心：绘制正方体
		// 参数：坐标(x,y,z)，宽、高、深，颜色
		DrawCube({ 0, 0, 0 }, 2.0f, 2.0f, 2.0f, RED);

		// 绘制正方体线框（方便看轮廓）
		DrawCubeWires({ 0, 0, 0 }, 2.0f, 2.0f, 2.0f, BLACK);

		DrawGrid(10, 1.0f); // 地面网格

		EndMode3D();

		DrawText("红色实心正方体 + 黑色线框", 10, 10, 20, BLACK);
		EndDrawing();
	}
	CloseWindow();
}