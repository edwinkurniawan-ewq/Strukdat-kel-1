#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <vector>

#include "imgui.h"

/**
 * Mini-game rahasia "Debug Invaders" bertema Red-Black Tree.
 * Dipicu saat pengguna mengetik kata kunci seperti "invaders", "debug invaders",
 * "shooter", atau "game" pada pencarian.
 */
class DebugInvadersGame {
public:
    DebugInvadersGame()
        : active_(false),
          openRequested_(false),
          gameOver_(false),
          score_(0),
          highScore_(0),
          wave_(1),
          lives_(3),
          playerX_(0.5f),
          shootCooldown_(0.0f),
          invulnTimer_(0.0f),
          enemyDir_(1.0f),
          enemyFireTimer_(1.0f),
          animTimer_(0.0f) {}

    bool isActive() const { return active_; }

    void start() {
        active_ = true;
        openRequested_ = true;
        resetGame();
    }

    void close() {
        active_ = false;
        openRequested_ = false;
    }

    void updateAndRender() {
        if (!active_) {
            return;
        }

        if (openRequested_) {
            ImGui::OpenPopup("DEBUG INVADERS");
            openRequested_ = false;
        }

        const ImVec2 center = ImGui::GetMainViewport()->GetCenter();
        ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
        ImGui::SetNextWindowSize(ImVec2(800.0f, 600.0f), ImGuiCond_Appearing);

        bool modalOpen = true;
        if (ImGui::BeginPopupModal("DEBUG INVADERS",
                                   &modalOpen,
                                   ImGuiWindowFlags_NoResize |
                                       ImGuiWindowFlags_NoNavInputs |
                                       ImGuiWindowFlags_NoScrollbar)) {
            const float dt = std::min(ImGui::GetIO().DeltaTime, 0.05f);
            animTimer_ += dt;

            drawHud();
            ImGui::Spacing();

            const float availW = ImGui::GetContentRegionAvail().x;
            const ImVec2 arenaSize(availW, 448.0f);
            const ImVec2 arenaOrigin = ImGui::GetCursorScreenPos();
            ImGui::InvisibleButton("##invaders_arena", arenaSize);
            const bool arenaHovered = ImGui::IsItemHovered();

            if (!gameOver_) {
                updateSimulation(dt, arenaSize, arenaHovered);
            } else {
                updateParticlesOnly(dt);
                if (ImGui::IsKeyPressed(ImGuiKey_R)) {
                    resetGame();
                }
            }

            renderArena(arenaOrigin, arenaSize);

            ImGui::Spacing();
            drawFooterControls();

            if (ImGui::IsKeyPressed(ImGuiKey_Escape)) {
                ImGui::CloseCurrentPopup();
                close();
            }

            ImGui::EndPopup();
        }

        if (!modalOpen) {
            close();
        }
    }

private:
    struct Bullet {
        float x;
        float y;
        float vy;
        bool fromPlayer;
    };

    struct Enemy {
        float x;
        float y;
        int row;
        bool alive;
    };

    struct Particle {
        float x;
        float y;
        float vx;
        float vy;
        float life;
        float maxLife;
        ImU32 color;
    };

    bool active_;
    bool openRequested_;
    bool gameOver_;
    int score_;
    int highScore_;
    int wave_;
    int lives_;
    float playerX_;       // Normalized [0.06 .. 0.94] of arena width
    float shootCooldown_;
    float invulnTimer_;
    float enemyDir_;
    float enemyFireTimer_;
    float animTimer_;

    std::vector<Enemy> enemies_;
    std::vector<Bullet> bullets_;
    std::vector<Particle> particles_;

    void resetGame() {
        gameOver_ = false;
        score_ = 0;
        wave_ = 1;
        lives_ = 3;
        playerX_ = 0.5f;
        shootCooldown_ = 0.0f;
        invulnTimer_ = 0.0f;
        bullets_.clear();
        particles_.clear();
        spawnWave(wave_);
    }

    void spawnWave(int wave) {
        enemies_.clear();
        bullets_.clear();
        enemyDir_ = 1.0f;
        enemyFireTimer_ = std::max(0.45f, 1.35f - static_cast<float>(wave - 1) * 0.12f);

        const int rows = 4;
        const int cols = 8;
        const float startX = 110.0f;
        const float spacingX = 74.0f;
        const float startY = 48.0f;
        const float spacingY = 42.0f;

        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                Enemy e;
                e.x = startX + static_cast<float>(c) * spacingX;
                e.y = startY + static_cast<float>(r) * spacingY;
                e.row = r;
                e.alive = true;
                enemies_.push_back(e);
            }
        }
    }

    void spawnExplosion(float x, float y, ImU32 color, int count = 12) {
        for (int i = 0; i < count; ++i) {
            const float angle = static_cast<float>(std::rand() % 360) * 3.14159f / 180.0f;
            const float speed = 55.0f + static_cast<float>(std::rand() % 130);
            Particle p;
            p.x = x;
            p.y = y;
            p.vx = std::cos(angle) * speed;
            p.vy = std::sin(angle) * speed;
            p.maxLife = 0.28f + static_cast<float>(std::rand() % 25) / 100.0f;
            p.life = p.maxLife;
            p.color = color;
            particles_.push_back(p);
        }
    }

    void updateParticlesOnly(float dt) {
        for (std::size_t i = 0; i < particles_.size();) {
            particles_[i].life -= dt;
            if (particles_[i].life <= 0.0f) {
                particles_.erase(particles_.begin() + static_cast<std::ptrdiff_t>(i));
            } else {
                particles_[i].x += particles_[i].vx * dt;
                particles_[i].y += particles_[i].vy * dt;
                ++i;
            }
        }
    }

    void updateSimulation(float dt, const ImVec2& arenaSize, bool arenaHovered) {
        if (shootCooldown_ > 0.0f) {
            shootCooldown_ -= dt;
        }
        if (invulnTimer_ > 0.0f) {
            invulnTimer_ -= dt;
        }

        // Gerak player
        float moveDir = 0.0f;
        if (ImGui::IsKeyDown(ImGuiKey_LeftArrow) || ImGui::IsKeyDown(ImGuiKey_A)) {
            moveDir -= 1.0f;
        }
        if (ImGui::IsKeyDown(ImGuiKey_RightArrow) || ImGui::IsKeyDown(ImGuiKey_D)) {
            moveDir += 1.0f;
        }
        playerX_ += moveDir * 0.62f * dt;
        playerX_ = std::clamp(playerX_, 0.06f, 0.94f);

        const float playerPixelX = playerX_ * arenaSize.x;
        const float playerPixelY = arenaSize.y - 30.0f;

        // Tembak laser
        const bool firePressed =
            ImGui::IsKeyDown(ImGuiKey_Space) ||
            ImGui::IsKeyDown(ImGuiKey_UpArrow) ||
            ImGui::IsKeyDown(ImGuiKey_W) ||
            (arenaHovered && ImGui::IsMouseDown(ImGuiMouseButton_Left));

        if (firePressed && shootCooldown_ <= 0.0f) {
            Bullet b;
            b.x = playerPixelX;
            b.y = playerPixelY - 16.0f;
            b.vy = -480.0f;
            b.fromPlayer = true;
            bullets_.push_back(b);
            shootCooldown_ = 0.19f;
        }

        // Hitung jumlah musuh hidup untuk percepatan dinamis
        int aliveCount = 0;
        for (std::size_t i = 0; i < enemies_.size(); ++i) {
            if (enemies_[i].alive) {
                ++aliveCount;
            }
        }

        if (aliveCount == 0) {
            ++wave_;
            spawnWave(wave_);
            return;
        }

        const float speedBoost = 1.0f + (32.0f - static_cast<float>(aliveCount)) * 0.035f;
        const float enemySpeed = (46.0f + static_cast<float>(wave_ - 1) * 12.0f) * speedBoost;

        bool hitEdge = false;
        for (std::size_t i = 0; i < enemies_.size(); ++i) {
            if (!enemies_[i].alive) {
                continue;
            }
            enemies_[i].x += enemyDir_ * enemySpeed * dt;
            if ((enemyDir_ > 0.0f && enemies_[i].x > arenaSize.x - 38.0f) ||
                (enemyDir_ < 0.0f && enemies_[i].x < 38.0f)) {
                hitEdge = true;
            }
        }

        if (hitEdge) {
            enemyDir_ = -enemyDir_;
            for (std::size_t i = 0; i < enemies_.size(); ++i) {
                if (!enemies_[i].alive) {
                    continue;
                }
                enemies_[i].y += 18.0f;
                if (enemies_[i].y >= playerPixelY - 22.0f) {
                    gameOver_ = true;
                }
            }
        }

        // Tembakan acak dari musuh yang hidup
        enemyFireTimer_ -= dt;
        if (enemyFireTimer_ <= 0.0f) {
            std::vector<std::size_t> aliveIndices;
            for (std::size_t i = 0; i < enemies_.size(); ++i) {
                if (enemies_[i].alive) {
                    aliveIndices.push_back(i);
                }
            }
            if (!aliveIndices.empty()) {
                const std::size_t pick = aliveIndices[static_cast<std::size_t>(std::rand()) % aliveIndices.size()];
                Bullet eb;
                eb.x = enemies_[pick].x;
                eb.y = enemies_[pick].y + 14.0f;
                eb.vy = 210.0f + static_cast<float>(wave_ - 1) * 22.0f;
                eb.fromPlayer = false;
                bullets_.push_back(eb);
            }
            enemyFireTimer_ = std::max(0.32f, 1.15f - static_cast<float>(wave_ - 1) * 0.10f);
        }

        // Update peluru & cek tabrakan
        for (std::size_t i = 0; i < bullets_.size();) {
            bullets_[i].y += bullets_[i].vy * dt;
            bool removeBullet = (bullets_[i].y < -12.0f || bullets_[i].y > arenaSize.y + 12.0f);

            if (!removeBullet && bullets_[i].fromPlayer) {
                for (std::size_t e = 0; e < enemies_.size(); ++e) {
                    if (!enemies_[e].alive) {
                        continue;
                    }
                    const float dx = std::fabs(bullets_[i].x - enemies_[e].x);
                    const float dy = std::fabs(bullets_[i].y - enemies_[e].y);
                    if (dx <= 22.0f && dy <= 14.0f) {
                        enemies_[e].alive = false;
                        removeBullet = true;
                        const int pts = (enemies_[e].row == 0) ? 30
                                      : (enemies_[e].row <= 2 ? 20 : 10);
                        score_ += pts;
                        if (score_ > highScore_) {
                            highScore_ = score_;
                        }
                        const ImU32 spark = (enemies_[e].row == 0)
                                                ? IM_COL32(255, 70, 88, 255)
                                                : IM_COL32(255, 175, 65, 255);
                        spawnExplosion(enemies_[e].x, enemies_[e].y, spark, 14);
                        break;
                    }
                }
            } else if (!removeBullet && !bullets_[i].fromPlayer && invulnTimer_ <= 0.0f) {
                const float dx = std::fabs(bullets_[i].x - playerPixelX);
                const float dy = std::fabs(bullets_[i].y - playerPixelY);
                if (dx <= 20.0f && dy <= 14.0f) {
                    removeBullet = true;
                    --lives_;
                    invulnTimer_ = 1.2f;
                    spawnExplosion(playerPixelX, playerPixelY, IM_COL32(255, 60, 75, 255), 18);
                    if (lives_ <= 0) {
                        lives_ = 0;
                        gameOver_ = true;
                    }
                }
            }

            if (removeBullet) {
                bullets_.erase(bullets_.begin() + static_cast<std::ptrdiff_t>(i));
            } else {
                ++i;
            }
        }

        updateParticlesOnly(dt);
    }

    void drawHud() {
        ImGui::AlignTextToFramePadding();
        ImGui::TextColored(ImVec4(0.98f, 0.34f, 0.40f, 1.0f), "SCORE: %d", score_);
        ImGui::SameLine(0.0f, 22.0f);
        ImGui::TextColored(ImVec4(1.00f, 0.74f, 0.28f, 1.0f), "HIGH: %d", highScore_);
        ImGui::SameLine(0.0f, 22.0f);
        ImGui::TextColored(ImVec4(0.92f, 0.90f, 0.92f, 1.0f), "WAVE: %d", wave_);
        ImGui::SameLine(0.0f, 22.0f);
        ImGui::TextColored(
            lives_ > 1 ? ImVec4(0.36f, 0.88f, 0.54f, 1.0f) : ImVec4(1.00f, 0.28f, 0.34f, 1.0f),
            "LIVES: %d", lives_);

        const float rightX = ImGui::GetWindowWidth() - 246.0f;
        if (rightX > ImGui::GetCursorPosX()) {
            ImGui::SameLine(rightX);
        } else {
            ImGui::SameLine();
        }
        if (ImGui::Button("RESTART", ImVec2(106.0f, 30.0f))) {
            resetGame();
        }
        ImGui::SameLine();
        if (ImGui::Button("EXIT", ImVec2(106.0f, 30.0f))) {
            ImGui::CloseCurrentPopup();
            close();
        }
    }

    void renderArena(const ImVec2& origin, const ImVec2& size) {
        ImDrawList* dl = ImGui::GetWindowDrawList();
        const ImVec2 arenaMax(origin.x + size.x, origin.y + size.y);

        // Background arena hitam pekat dengan subtle grid merah
        dl->AddRectFilled(origin, arenaMax, IM_COL32(10, 5, 7, 255), 8.0f);
        for (float gx = 48.0f; gx < size.x; gx += 48.0f) {
            dl->AddLine(ImVec2(origin.x + gx, origin.y),
                        ImVec2(origin.x + gx, arenaMax.y),
                        IM_COL32(85, 16, 24, 38), 1.0f);
        }
        for (float gy = 48.0f; gy < size.y; gy += 48.0f) {
            dl->AddLine(ImVec2(origin.x, origin.y + gy),
                        ImVec2(arenaMax.x, origin.y + gy),
                        IM_COL32(85, 16, 24, 38), 1.0f);
        }
        dl->AddRect(origin, arenaMax, IM_COL32(195, 36, 54, 190), 8.0f, 0, 1.8f);

        // Render musuh (Bug / Error Invaders)
        ImFont* font = ImGui::GetFont();
        for (std::size_t i = 0; i < enemies_.size(); ++i) {
            if (!enemies_[i].alive) {
                continue;
            }
            const float ex = origin.x + enemies_[i].x;
            const float ey = origin.y + enemies_[i].y;
            const bool isBossRow = (enemies_[i].row == 0);
            const bool isMidRow = (enemies_[i].row <= 2);

            const ImU32 fill = isBossRow
                                   ? IM_COL32(190, 22, 38, 255)
                                   : (isMidRow ? IM_COL32(115, 18, 28, 255)
                                               : IM_COL32(24, 18, 22, 255));
            const ImU32 border = isBossRow
                                     ? IM_COL32(255, 92, 108, 255)
                                     : IM_COL32(220, 58, 74, 255);
            const char* tag = isBossRow ? "SEG" : (isMidRow ? "LEAK" : "ERR");

            const ImVec2 bMin(ex - 21.0f, ey - 12.0f);
            const ImVec2 bMax(ex + 21.0f, ey + 12.0f);
            dl->AddRectFilled(bMin, bMax, fill, 5.0f);
            dl->AddRect(bMin, bMax, border, 5.0f, 0, 1.5f);

            const ImVec2 tSize = font->CalcTextSizeA(11.0f, 100.0f, 0.0f, tag);
            dl->AddText(font, 11.0f,
                        ImVec2(ex - tSize.x * 0.5f, ey - tSize.y * 0.5f),
                        IM_COL32(248, 242, 242, 255), tag);
        }

        // Render peluru
        for (std::size_t i = 0; i < bullets_.size(); ++i) {
            const float bx = origin.x + bullets_[i].x;
            const float by = origin.y + bullets_[i].y;
            if (bullets_[i].fromPlayer) {
                dl->AddRectFilled(ImVec2(bx - 2.5f, by - 9.0f),
                                  ImVec2(bx + 2.5f, by + 6.0f),
                                  IM_COL32(255, 210, 90, 255), 2.0f);
            } else {
                dl->AddRectFilled(ImVec2(bx - 3.0f, by - 6.0f),
                                  ImVec2(bx + 3.0f, by + 6.0f),
                                  IM_COL32(255, 55, 75, 255), 2.0f);
            }
        }

        // Render partikel ledakan
        for (std::size_t i = 0; i < particles_.size(); ++i) {
            const float ratio = std::max(0.0f, particles_[i].life / particles_[i].maxLife);
            dl->AddCircleFilled(
                ImVec2(origin.x + particles_[i].x, origin.y + particles_[i].y),
                3.5f * ratio, particles_[i].color);
        }

        // Render pesawat player (Debugger Ship)
        const bool blinkHide = (invulnTimer_ > 0.0f) &&
                               (static_cast<int>(animTimer_ * 14.0f) % 2 == 0);
        if (!blinkHide && !gameOver_) {
            const float px = origin.x + playerX_ * size.x;
            const float py = origin.y + size.y - 30.0f;
            dl->AddTriangleFilled(
                ImVec2(px, py - 15.0f),
                ImVec2(px - 19.0f, py + 11.0f),
                ImVec2(px + 19.0f, py + 11.0f),
                IM_COL32(220, 34, 52, 255));
            dl->AddTriangle(
                ImVec2(px, py - 15.0f),
                ImVec2(px - 19.0f, py + 11.0f),
                ImVec2(px + 19.0f, py + 11.0f),
                IM_COL32(255, 235, 235, 255), 1.8f);
            dl->AddCircleFilled(ImVec2(px, py + 1.0f), 4.0f, IM_COL32(255, 205, 85, 255));
        }

        // Overlay Game Over
        if (gameOver_) {
            dl->AddRectFilled(origin, arenaMax, IM_COL32(10, 4, 6, 195), 8.0f);
            const char* title = "SYSTEM CRASHED - GAME OVER";
            const ImVec2 tSize = font->CalcTextSizeA(28.0f, 700.0f, 0.0f, title);
            dl->AddText(font, 28.0f,
                        ImVec2(origin.x + (size.x - tSize.x) * 0.5f,
                               origin.y + size.y * 0.40f),
                        IM_COL32(255, 72, 88, 255), title);

            char sub[64];
            std::snprintf(sub, sizeof(sub), "Final Score: %d   |   Tekan R untuk Main Lagi", score_);
            const ImVec2 sSize = font->CalcTextSizeA(18.0f, 700.0f, 0.0f, sub);
            dl->AddText(font, 18.0f,
                        ImVec2(origin.x + (size.x - sSize.x) * 0.5f,
                               origin.y + size.y * 0.52f),
                        IM_COL32(245, 240, 240, 255), sub);
        }
    }

    void drawFooterControls() {
        ImGui::TextColored(ImVec4(0.75f, 0.72f, 0.74f, 1.0f),
                           "Kontrol: [A / D] atau [Panah Kiri / Kanan] = Gerak   |   "
                           "[Space / Klik] = Tembak   |   [R] = Restart   |   [Esc] = Keluar");
    }
};
