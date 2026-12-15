// main.cpp - Interpolation Search Visualiser (CE 373, Group 9)
// GUI: raylib + raygui (light/white default theme with dark toggle). Language: C++17.
#include <algorithm>
#include <cstring>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "raylib.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

#include "interpolation_search.hpp"

using namespace isearch;

namespace {

// ---------- constants and palette ----------
const std::vector<int> kDefaultData = {3, 8, 14, 21, 27, 35, 42, 50, 58, 66, 73, 81, 90, 97};
const int kDefaultTarget = 66;
const int kW = 1200, kH = 740;

const Color kRange = {37, 99, 235, 255}, kProbe = {249, 115, 22, 255};
const Color kFound = {22, 163, 74, 255}, kAccent = {79, 70, 229, 255};

bool gDark = false;
Color kBg, kPanel, kPanel2, kBorder, kText, kMuted, kDiscard, kTargetC, kSecBtnText, kNoticeC;

void applyThemePalette() {
    if (gDark) {
        kBg = {15, 23, 42, 255};
        kPanel = {30, 41, 59, 255};
        kPanel2 = {51, 65, 85, 255};
        kBorder = {51, 65, 85, 255};
        kText = {226, 232, 240, 255};
        kMuted = {148, 163, 184, 255};
        kDiscard = {71, 85, 105, 255};
        kTargetC = {250, 204, 21, 255};
        kSecBtnText = WHITE;
        kNoticeC = {252, 165, 165, 255};
    } else {
        kBg = {255, 255, 255, 255};
        kPanel = {248, 250, 252, 255};
        kPanel2 = {226, 232, 240, 255};
        kBorder = {203, 213, 225, 255};
        kText = {15, 23, 42, 255};
        kMuted = {71, 85, 105, 255};
        kDiscard = {148, 163, 184, 255};
        kTargetC = {180, 83, 9, 255};
        kSecBtnText = {15, 23, 42, 255};
        kNoticeC = {185, 28, 28, 255};
    }
}

Font gFont, gBold;
Texture2D gLogo{}, gUmatLogo{};
bool gHasLogo = false, gHasUmatLogo = false;

// ---------- drawing helpers ----------
void text(const std::string& s, float x, float y, float size, Color c, bool bold = false) {
    DrawTextEx(bold ? gBold : gFont, s.c_str(), {x, y}, size, 0.5f, c);
}
float textWidth(const std::string& s, float size, bool bold = false) {
    return MeasureTextEx(bold ? gBold : gFont, s.c_str(), size, 0.5f).x;
}
void textCentered(const std::string& s, float cx, float y, float size, Color c, bool bold = false) {
    text(s, cx - textWidth(s, size, bold) / 2, y, size, c, bold);
}
void roundRect(Rectangle r, float radius, Color c) {
    DrawRectangleRounded(r, std::min(1.0f, 2 * radius / std::min(r.width, r.height)), 10, c);
}
void cardBox(Rectangle r, float radius = 14.0f) {
    roundRect(r, radius, kPanel);
    if (!gDark) {
        DrawRectangleRoundedLinesEx(r, std::min(1.0f, 2 * radius / std::min(r.width, r.height)), 10, 1.0f, kBorder);
    }
}
Color lerpColor(Color a, Color b, float t) {
    return {static_cast<unsigned char>(a.r + (b.r - a.r) * t), static_cast<unsigned char>(a.g + (b.g - a.g) * t),
            static_cast<unsigned char>(a.b + (b.b - a.b) * t), 255};
}
std::vector<std::string> wrap(const std::string& s, float size, float maxW) {
    std::vector<std::string> lines;
    std::istringstream in(s);
    std::string word, line;
    while (in >> word) {
        std::string t = line.empty() ? word : line + " " + word;
        if (textWidth(t, size) > maxW && !line.empty()) { lines.push_back(line); line = word; }
        else line = t;
    }
    if (!line.empty()) lines.push_back(line);
    return lines;
}
// Rounded button with hover/press feedback; returns true when clicked.
bool button(Rectangle r, const char* label, Color base, bool enabled = true, Color textCol = WHITE, float fontSize = 19) {
    Vector2 m = GetMousePosition();
    bool hot = enabled && CheckCollisionPointRec(m, r);
    Color c = !enabled ? lerpColor(kPanel, base, 0.28f)
                       : hot ? (IsMouseButtonDown(MOUSE_LEFT_BUTTON) ? ColorBrightness(base, -0.15f)
                                                                      : ColorBrightness(base, gDark ? 0.15f : -0.07f))
                             : base;
    roundRect(r, 9, c);
    textCentered(label, r.x + r.width / 2, r.y + r.height / 2 - fontSize * 0.52f, fontSize, enabled ? textCol : kMuted, true);
    return hot && IsMouseButtonReleased(MOUSE_LEFT_BUTTON);
}

std::string joinData(const std::vector<int>& v) {
    std::string s;
    for (std::size_t i = 0; i < v.size(); ++i) s += (i ? ", " : "") + std::to_string(v[i]);
    return s;
}

// ---------- application state ----------
struct App {
    std::vector<int> data = kDefaultData;
    std::vector<Step> trace;
    std::vector<Color> shown;  // current (animated) bar colours
    int current = -1;          // index into trace of the step being displayed
    bool built = false, running = false, finished = false, sliderDrag = false;
    float speed = 4.0f;        // 1 (slow) .. 10 (fast)
    double timer = 0.0;
    char dataBuf[2048], targetBuf[32];
    bool dataEdit = false, targetEdit = false;
    std::string status = "Ready", notice, operation = "Press Start or Step to begin.", result;

    App() { setData(kDefaultData, kDefaultTarget); }

    void setData(std::vector<int> values, int target) {
        data = std::move(values);
        std::strncpy(dataBuf, joinData(data).c_str(), sizeof(dataBuf) - 1);
        dataBuf[sizeof(dataBuf) - 1] = '\0';
        std::strncpy(targetBuf, std::to_string(target).c_str(), sizeof(targetBuf) - 1);
        targetBuf[sizeof(targetBuf) - 1] = '\0';
        reset();
    }
    void reset() {
        trace.clear();
        shown.clear();
        current = -1;
        built = running = finished = false;
        timer = 0.0;
        status = "Ready";
        operation = "Press Start or Step to begin.";
        result.clear();
    }
    void applyCustom() {
        std::vector<int> values;
        std::string error;
        if (!parseDataset(dataBuf, values, error)) { notice = "Error: " + error; return; }
        int target = 0;
        if (!parseTarget(targetBuf, target, error)) { notice = "Error: " + error; return; }
        bool wasSorted = isSortedAscending(values);
        if (!wasSorted) insertionSort(values);  // documented preprocessing: the search needs sorted data
        notice = wasSorted ? "" : "Input was unsorted, so it was sorted first (interpolation search needs sorted data).";
        setData(values, target);
    }
    void randomize() {
        static std::mt19937 rng{std::random_device{}()};
        std::size_t n = 10 + rng() % 11;
        std::vector<int> values;
        while (values.size() < n) {
            int v = static_cast<int>(rng() % 250) - 50;
            if (std::find(values.begin(), values.end(), v) == values.end()) values.push_back(v);
        }
        insertionSort(values);
        notice = "";
        setData(values, values[rng() % values.size()]);
    }
    bool build() {
        if (built) return true;
        std::string error;
        int target = 0;
        if (!parseTarget(targetBuf, target, error)) { notice = "Error: " + error; return false; }
        std::vector<int> values;
        if (!parseDataset(dataBuf, values, error)) { notice = "Error: " + error; return false; }
        bool wasSorted = isSortedAscending(values);
        if (!wasSorted) insertionSort(values);
        setData(values, target);
        interpolationSearch(data, target, &trace);
        current = -1;
        built = true;
        notice = wasSorted ? "" : "Input was unsorted, so it was sorted first (interpolation search needs sorted data).";
        return true;
    }
    void advance() {
        if (!built || finished) return;
        if (current + 1 < static_cast<int>(trace.size())) ++current;
        const Step& s = trace[current];
        operation = s.message;
        if (s.found != kNotDone) {
            finished = true;
            running = false;
            status = "Finished";
            result = s.found >= 0 ? "FOUND at index " + std::to_string(s.found) + "  |  " + std::to_string(s.comparisons) + " comparison(s)"
                                  : "NOT FOUND  |  " + std::to_string(s.comparisons) + " comparison(s)";
        }
    }
    void update(float dt) {
        if (!running) return;
        timer += dt;
        if (timer >= 1.1f - speed * 0.1f) { timer = 0.0; advance(); }
    }
};

// ---------- chart ----------
void drawChart(App& app, Rectangle card) {
    cardBox(card, 14);
    text("ARRAY VISUALISATION", card.x + 20, card.y + 14, 15, kMuted, true);
    const std::vector<int>& d = app.data;
    int n = static_cast<int>(d.size());
    if (n == 0) return;
    const Step* s = app.current >= 0 ? &app.trace[app.current] : nullptr;
    float px = card.x + 20, pw = card.width - 40, baseline = card.y + 272, maxH = 180, minH = 24;
    float lo = static_cast<float>(d.front()), hi = static_cast<float>(d.back());
    float span = hi == lo ? 1.0f : hi - lo, slot = pw / n, barW = slot * 0.74f;
    auto heightOf = [&](float v) { return minH + (v - lo) / span * (maxH - minH); };

    // dashed target line: shows where the searched value sits relative to the data
    int tv = 0;
    std::string targetError;
    bool validTarget = parseTarget(app.targetBuf, tv, targetError);
    float lineY = 0;
    if (validTarget) {
        lineY = baseline - heightOf(std::max(lo, std::min(hi, static_cast<float>(tv))));
        for (float x = px; x < px + pw; x += 14) DrawLineEx({x, lineY}, {x + 7, lineY}, 2, Fade(kTargetC, 0.8f));
    }

    app.shown.resize(n, kRange);
    for (int i = 0; i < n; ++i) {
        Color want = kRange;
        bool probe = false, found = false;
        if (s) {
            if (s->found >= 0 && i == s->found) { want = kFound; found = true; }
            else if (i == s->pos) { want = kProbe; probe = true; }
            else if (i < s->low || i > s->high) want = kDiscard;
        }
        app.shown[i] = lerpColor(app.shown[i], want, 0.18f);  // smooth colour transition
        float cx = px + (i + 0.5f) * slot, h = heightOf(static_cast<float>(d[i]));
        Rectangle bar = {cx - barW / 2, baseline - h, barW, h};
        if (probe || found) roundRect({bar.x - 4, bar.y - 4, bar.width + 8, bar.height + 8}, 10, Fade(want, 0.25f));
        roundRect(bar, std::min(8.0f, barW / 3), app.shown[i]);
        if (n <= 45) textCentered(std::to_string(d[i]), cx, bar.y - 24, n <= 24 ? 17 : 12, kText, true);
        if (n <= 30) textCentered(std::to_string(i), cx, baseline + 5, 14, kMuted);
        if (probe) DrawTriangle({cx - 8, bar.y - 52}, {cx, bar.y - 42}, {cx + 8, bar.y - 52}, kProbe);  // probe arrow
    }
    if (s && s->found == kNotDone) {  // low / high range markers
        auto marker = [&](int idx, const char* label, Color c, float dy) {
            if (idx < 0 || idx >= n || n > 30) return;
            float cx = px + (idx + 0.5f) * slot, y = baseline + 24;
            DrawTriangle({cx - 7, y + 9}, {cx + 7, y + 9}, {cx, y}, c);
            textCentered(label, cx, y + 11 + dy, 14, c, true);
        };
        Color lowC = gDark ? Color{56, 189, 248, 255} : Color{2, 132, 199, 255};
        Color highC = gDark ? Color{244, 114, 182, 255} : Color{219, 39, 119, 255};
        if (s->low == s->high) marker(s->low, "low=high", lowC, 0);
        else { marker(s->low, "low", lowC, 0); marker(s->high, "high", highC, 0); }
    }
    if (validTarget) {  // target label pill
        std::string label = "target = " + std::to_string(tv);
        float w = textWidth(label, 15, true) + 20;
        Rectangle pill = {px, lineY - 30, w, 24};
        roundRect(pill, 12, Fade(gDark ? kBg : WHITE, 0.95f));
        if (!gDark) DrawRectangleRoundedLinesEx(pill, 1.0f, 8, 1.0f, Fade(kTargetC, 0.6f));
        textCentered(label, pill.x + w / 2, pill.y + 3, 15, kTargetC, true);
    }
}

void loadLogo() {
    const std::string appDir = GetApplicationDirectory();
    auto loadOne = [&](const char* file, Texture2D& tex, bool& flag, bool setIcon) {
        const std::string candidates[] = {appDir + "assets/" + file, std::string("assets/") + file,
                                          std::string("Source_Code/assets/") + file,
                                          std::string("../Source_Code/assets/") + file};
        for (const std::string& p : candidates) {
            if (!FileExists(p.c_str())) continue;
            Image img = LoadImage(p.c_str());
            if (img.data) {
                if (setIcon) SetWindowIcon(img);
                tex = LoadTextureFromImage(img);
                if (tex.id != 0) {
                    SetTextureFilter(tex, TEXTURE_FILTER_BILINEAR);
                    flag = true;
                }
                UnloadImage(img);
                return;
            }
        }
    };
    loadOne("app_logo.png", gLogo, gHasLogo, true);
    loadOne("umat_logo.png", gUmatLogo, gHasUmatLogo, false);
}

void drawLogo(Rectangle r) {
    if (gHasLogo) {
        DrawTexturePro(gLogo, {0, 0, static_cast<float>(gLogo.width), static_cast<float>(gLogo.height)}, r, {0, 0},
                       0.0f, WHITE);
        return;
    }
    roundRect(r, 10, kBg);
    DrawRectangleRoundedLinesEx(r, 0.22f, 8, 1.5f, kAccent);
    const Color cols[] = {kDiscard, kRange, kProbe, kFound};
    const float heights[] = {0.26f, 0.42f, 0.58f, 0.72f};
    float bw = r.width * 0.14f, gap = r.width * 0.06f;
    float x0 = r.x + r.width * 0.13f, base = r.y + r.height * 0.84f;
    for (int i = 0; i < 4; ++i) {
        float h = r.height * heights[i];
        roundRect({x0 + i * (bw + gap), base - h, bw, h}, 2.5f, cols[i]);
    }
}

void loadFonts() {
    const char* regular[] = {"C:/Windows/Fonts/segoeui.ttf", "/System/Library/Fonts/Supplemental/Arial.ttf",
                             "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"};
    const char* bold[] = {"C:/Windows/Fonts/segoeuib.ttf", "/System/Library/Fonts/Supplemental/Arial Bold.ttf",
                          "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf"};
    gFont = GetFontDefault();
    gBold = gFont;
    for (const char* p : regular) if (FileExists(p)) { gFont = LoadFontEx(p, 40, nullptr, 0); break; }
    gBold = gFont;
    for (const char* p : bold) if (FileExists(p)) { gBold = LoadFontEx(p, 40, nullptr, 0); break; }
    SetTextureFilter(gFont.texture, TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(gBold.texture, TEXTURE_FILTER_BILINEAR);
}

void styleGui() {  // theme for the raygui text boxes
    GuiSetFont(gFont);
    GuiSetStyle(DEFAULT, TEXT_SIZE, 19);
    GuiSetStyle(DEFAULT, BACKGROUND_COLOR, ColorToInt(kBg));
    const int props[][2] = {{BORDER_COLOR_NORMAL, 0}, {BASE_COLOR_NORMAL, 1}, {TEXT_COLOR_NORMAL, 2},
                            {BORDER_COLOR_FOCUSED, 3}, {BASE_COLOR_FOCUSED, 1}, {TEXT_COLOR_FOCUSED, 2},
                            {BORDER_COLOR_PRESSED, 3}, {BASE_COLOR_PRESSED, 4}, {TEXT_COLOR_PRESSED, 2}};
    const Color pal[] = {kBorder, kBg, kText, kAccent, gDark ? Color{30, 27, 75, 255} : Color{238, 242, 255, 255}};
    for (const auto& p : props) GuiSetStyle(DEFAULT, p[0], ColorToInt(pal[p[1]]));
}

Color statusColour(const std::string& s) {
    if (s == "Running") return {22, 163, 74, 255};
    if (s == "Paused") return {217, 119, 6, 255};
    if (s == "Stepping") return {37, 99, 235, 255};
    if (s == "Finished") return {147, 51, 234, 255};
    return {100, 116, 139, 255};
}

void statTile(Rectangle r, const char* label, const std::string& value) {
    cardBox(r, 12);
    text(label, r.x + 16, r.y + 10, 14, kMuted, true);
    text(value, r.x + 16, r.y + 28, 30, kText, true);
}

}  // namespace

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(kW, kH, "Interpolation Search Visualiser - Group 9");
    SetTargetFPS(60);
    applyThemePalette();
    loadLogo();
    loadFonts();
    styleGui();
    App app;

    while (!WindowShouldClose()) {
        app.update(GetFrameTime());
        Vector2 m = GetMousePosition();

        BeginDrawing();
        ClearBackground(kBg);

        // header
        DrawRectangle(0, 0, kW, 70, kPanel);
        if (!gDark) DrawLineEx({0, 70}, {static_cast<float>(kW), 70}, 1.0f, kBorder);
        DrawRectangle(0, 0, 8, 70, kAccent);
        drawLogo({22, 12, 46, 46});
        text("Interpolation Search", 80, 8, 30, kText, true);
        text("University of Mines and Technology (UMaT)  |  Group 9  |  CE 373", 82, 44, 15, kMuted);
        if (button({kW - 318.0f, 19, 80, 32}, gDark ? "Light" : "Dark", kPanel2, true, kSecBtnText, 16)) {
            gDark = !gDark;
            applyThemePalette();
            styleGui();
        }
        if (gHasUmatLogo) {
            if (gDark) roundRect({kW - 226.0f, 11, 48, 48}, 10, Fade(WHITE, 0.92f));
            DrawTexturePro(gUmatLogo,
                           {0, 0, static_cast<float>(gUmatLogo.width), static_cast<float>(gUmatLogo.height)},
                           {kW - 223.0f, 14, 42, 42}, {0, 0}, 0.0f, WHITE);
        }
        Rectangle pill = {kW - 28.0f - 140, 20, 140, 30};
        roundRect(pill, 15, statusColour(app.status));
        textCentered(app.status, pill.x + 70, pill.y + 4, 18, WHITE, true);

        // control panel
        cardBox({20, 82, kW - 40.0f, 104}, 14);
        Rectangle dataR = {112, 94, 520, 34}, targetR = {1042, 94, 130, 34};
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {  // click outside a box ends editing
            if (!CheckCollisionPointRec(m, dataR)) app.dataEdit = false;
            if (!CheckCollisionPointRec(m, targetR)) app.targetEdit = false;
        }
        text("Dataset", 36, 99, 17, kMuted, true);
        if (GuiTextBox(dataR, app.dataBuf, sizeof(app.dataBuf), app.dataEdit)) app.dataEdit = !app.dataEdit;
        if (button({644, 94, 134, 34}, "Apply custom", kAccent)) app.applyCustom();
        if (button({786, 94, 90, 34}, "Random", kPanel2, true, kSecBtnText)) app.randomize();
        if (button({884, 94, 90, 34}, "Default", kPanel2, true, kSecBtnText)) { app.notice = ""; app.setData(kDefaultData, kDefaultTarget); }
        text("Target", 988, 99, 17, kMuted, true);
        if (GuiTextBox(targetR, app.targetBuf, sizeof(app.targetBuf), app.targetEdit)) app.targetEdit = !app.targetEdit;

        bool canPause = app.built && !app.finished;
        if (button({36, 138, 112, 38}, "Start", {22, 163, 74, 255})) {
            if (app.finished) app.reset();
            if (app.build()) { app.running = true; app.status = "Running"; }
        }
        if (button({156, 138, 112, 38}, app.running ? "Pause" : "Resume", {217, 119, 6, 255}, canPause)) {
            app.running = !app.running;
            app.status = app.running ? "Running" : "Paused";
        }
        if (button({276, 138, 112, 38}, "Step", {79, 70, 229, 255})) {
            if (app.finished) app.reset();
            if (app.build()) { app.running = false; app.status = "Stepping"; app.advance(); }
        }
        if (button({396, 138, 112, 38}, "Reset", kPanel2, true, kSecBtnText)) app.reset();

        // speed slider (custom widget)
        Rectangle track = {640, 152, 260, 10};
        text("Speed", 516, 146, 17, kMuted, true);
        Rectangle hit = {track.x - 10, track.y - 12, track.width + 20, track.height + 24};
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(m, hit)) app.sliderDrag = true;
        if (!IsMouseButtonDown(MOUSE_LEFT_BUTTON)) app.sliderDrag = false;
        if (app.sliderDrag) app.speed = 1.0f + std::max(0.0f, std::min(1.0f, (m.x - track.x) / track.width)) * 9.0f;
        float frac = (app.speed - 1.0f) / 9.0f;
        roundRect(track, 5, kPanel2);
        roundRect({track.x, track.y, track.width * frac, track.height}, 5, kAccent);
        DrawCircle(static_cast<int>(track.x + track.width * frac), static_cast<int>(track.y + 5), 11, kAccent);
        DrawCircle(static_cast<int>(track.x + track.width * frac), static_cast<int>(track.y + 5), 7, WHITE);
        text("slow", 592, 147, 14, kMuted);
        text("fast", 912, 147, 14, kMuted);

        // chart
        drawChart(app, {20, 198, kW - 40.0f, 322});

        // operation card
        cardBox({20, 532, 620, 134}, 14);
        text("CURRENT OPERATION", 40, 544, 14, kMuted, true);
        float ly = 568;
        for (const std::string& line : wrap(app.operation, 19, 580)) { text(line, 40, ly, 19, kText); ly += 25; }
        text("pos = low + (target - arr[low]) * (high - low) / (arr[high] - arr[low])", 40, 640, 14, kTargetC);

        // stats and result
        int comps = app.current >= 0 ? app.trace[app.current].comparisons : 0;
        statTile({652, 532, 168, 64}, "COMPARISONS", std::to_string(comps));
        statTile({832, 532, 168, 64}, "STEPS", std::to_string(app.current + 1));
        statTile({1012, 532, 168, 64}, "ELEMENTS", std::to_string(app.data.size()));
        Rectangle banner = {652, 608, 528, 58};
        bool found = app.result.rfind("FOUND", 0) == 0;
        if (app.result.empty()) {
            cardBox(banner, 12);
        } else {
            roundRect(banner, 12, found ? Color{22, 101, 52, 255} : Color{185, 28, 28, 255});
            DrawRectangleRoundedLinesEx(banner, 0.2f, 10, 2, found ? kFound : Color{239, 68, 68, 255});
        }
        textCentered(app.result.empty() ? "Result will appear here" : app.result, banner.x + banner.width / 2, banner.y + 16, 24,
                     app.result.empty() ? kMuted : WHITE, !app.result.empty());

        // legend and notices
        const struct { Color c; const char* label; } legend[] = {{kRange, "In range"}, {kDiscard, "Discarded"}, {kProbe, "Probe"},
                                                                 {kFound, "Found"}, {kTargetC, "Target value"}};
        float lx = 24;
        for (const auto& item : legend) {
            DrawCircle(static_cast<int>(lx + 6), 688, 6, item.c);
            text(item.label, lx + 18, 679, 15, kMuted);
            lx += 40 + textWidth(item.label, 15);
        }
        if (!app.notice.empty()) text(app.notice, 24, 705, 16, kNoticeC);

        EndDrawing();
    }
    if (gHasLogo) UnloadTexture(gLogo);
    if (gHasUmatLogo) UnloadTexture(gUmatLogo);
    CloseWindow();
    return 0;
}
