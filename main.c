#include <math.h>
#include <raylib.h>
#include <raymath.h>

#define RAYCOUNT 360

void generateRays(Vector2 pos, float r1, Vector2 c2, float r2);
void updateRigidCircle(Vector2* pos, Vector2* vel, float radius);

int main(void)
{
    InitWindow(1400, 900, "Raytracing 2D");
    SetTargetFPS(300);

    Vector2 c1 = {400, 400};
    Vector2 c2 = {800, 400};
    Vector2 v2 = {1, 1};
    float r1 = 40;
    float r2 = 150;
    bool drag1 = false;

    while(!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointCircle(mouse, c1, r1))
            drag1 = true;
        if (IsMouseButtonReleased(MOUSE_LEFT_BUTTON))
            drag1 = false;
        if (drag1)
            c1 = mouse;

        updateRigidCircle(&c2, &v2, r2);

        BeginDrawing();
        ClearBackground(BLACK);
        DrawFPS(10, 10);

        generateRays(c1, r1, c2, r2);
        DrawCircleV(c1, r1, RAYWHITE);
        DrawCircleV(c2, r2, RAYWHITE);

        EndDrawing();
    }

    CloseWindow();

    return 0;
}

void updateRigidCircle(Vector2* pos, Vector2* vel, float radius)
{
    pos->x += vel->x;
    pos->y += vel->y;

    if(pos->x + radius >= GetScreenWidth())
    {
        pos->x = GetScreenWidth() - radius;
        vel->x = -vel->x;
    }
    if(pos->x - radius <= 0)
    {
        pos->x = radius;
        vel->x = -vel->x;
    }
    if(pos->y - radius <= 0)
    {
        pos->y = radius;
        vel->y = -vel->y;
    }
    if(pos->y + radius >= GetScreenHeight())
    {
        pos->y = GetScreenHeight() - radius;
        vel->y = -vel->y;
    }
}

void generateRays(Vector2 pos, float r1, Vector2 c2, float r2)
{
    float angleStep = 360.0f / RAYCOUNT;
    for(int i = 0; i < RAYCOUNT; i++)
    {
        float angle = i * angleStep * DEG2RAD;
        float end_x = pos.x + r1 * cosf(angle);
        float end_y = pos.y + r1 * sinf(angle);
        Vector2 end_pos = (Vector2){end_x, end_y};
        Vector2 dir = {cosf(angle), sinf(angle)};
        while(1)
        {
            end_pos.x += dir.x;
            end_pos.y += dir.y;
            if(CheckCollisionCircleLine(c2, r2, pos, end_pos)) break;
            if(end_pos.x >= GetScreenWidth() || end_pos.x <= 0 || end_pos.y >= GetScreenHeight() || end_pos.y <= 0) break;
        }

        DrawLineV(pos, end_pos, YELLOW);
    }
}
