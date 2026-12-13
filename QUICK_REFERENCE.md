# BMEngine Quick Reference

BMEngine is a C++17 game template built with raylib. It also includes optional Box2D physics and raymedia video support. The executable target is `BME`.

## Build and run

```bash
cmake -S . -B build
cmake --build build -j
cd build
./BME
```

To rebuild through the repository script:

```bash
sh autobuild.sh 4
```

Toggle optional integrations in `CMakeLists.txt` or at configure time:

```bash
cmake -S . -B build -DUSE_BOX2D=ON -DUSE_RAYMEDIA=ON
```

The build copies `assets/` next to the executable. Relative asset paths therefore depend on the process working directory.

## Repository map

| Path | Purpose |
|---|---|
| `main.cpp` | Starts `Play::playgame()` |
| `game/include/game.hpp` | Top-level game configuration |
| `game/src/main/game.cpp` | Game initialization, update, and draw |
| `game/include/screen_ex.hpp` | Example screen classes |
| `game/src/main/screen_ex.cpp` | Example screen implementations |
| `engine/include/` | Public engine headers |
| `engine/src/` | Engine implementations |
| `engine/madokascript-engine/` | MadokaScript parser and interpreter |
| `assets/` | Fonts, textures, TMX maps, CSV files, and `.mad` scripts |

The shared engine object is:

```cpp
extern Engine BME;
```

It includes `BME.AM`, `BME.DM`, `BME.screens`, `BME.TB`, `BME.madloader`, `BME.animation`, `BME.SAVE`, `BME.pxCollision`, and more.

## Top-level game lifecycle

The template follows this lifecycle:

```text
main()
  -> Play::playgame()
    -> Play::Init()
      -> Game::Init()
    -> loop: Update() -> Canvas() -> Draw()
    -> Play::Unload()
```

Configure the top-level game in `game.hpp`:

```cpp
struct DevConfigs
{
    static constexpr bool DEBUG_VIEW = true;
    static constexpr bool USE_AUDIO = false;
};

struct GameCanvasConfigs
{
    int cWidth = 640;
    int cHeight = 480;
    std::string gameCanvasName = "gamecanvas";
};
```

Example initialization:

```cpp
void Game::Init()
{
    BME.EUtils.madSetString("name", "EisenW");

    BME.screens.add("world", &worldScreen);
    BME.screens.add("menu", &menuScreen);
    menuScreen.LazyInit = true;

    BME.screens.InitAll();
    BME.screens.switchTo("world");
    gameNotReady = false;
}

void Game::Update()
{
    BME.screens.Update();
}

void Game::Draw(Renderer& r)
{
    r.Submit(Layer::BACKGROUND, []() {
        DrawRectangle(0, 0, 640, 480, SKYBLUE);
    });

    BME.screens.Draw(r);
}
```

Set `gameNotReady = false` only after setup is complete. Set `DEV_MODE` in `engine/include/debug.hpp` to `false` for release builds.

## Screens

Create a class derived from `IScreen`:

```cpp
class WorldScreen : public IScreen
{
public:
    void Init() override;
    void Update() override;
    void Draw(Renderer& r) override;

private:
    Vector2 player = {100, 100};
};
```

Screen switching is performed by setting `nextScreen` during `Update()`:

```cpp
void WorldScreen::Update()
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        nextScreen = "menu";
    }
}
```

Register and start screens:

```cpp
BME.screens.add("world", &worldScreen);
BME.screens.add("menu", &menuScreen);

menuScreen.LazyInit = true;
BME.screens.InitAll();
BME.screens.switchTo("world");
```

`LazyInit = true` calls `Init()` only when that screen is first selected. `ScreenManager::getCurrentID()` returns the active screen name.

## Rendering

Submit generic draw work:

```cpp
r.Submit(Layer::OBJECT, [&]() {
    DrawRectangleV(playerPosition, {32, 32}, RED);
}, playerPosition.y);
```

Submit a texture:

```cpp
Texture2D& texture = BME.AM.getTexture("assets/player.png");

r.SubmitTexture(texture,
                 {0, 0, 32, 32},
                 playerPosition,
                 Layer::OBJECT,
                 playerPosition.y);
```

`Renderer::RenderLayers()` sorts commands by layer and then by ascending `sortY`, then clears the command queue.

Available layers:

```cpp
enum struct Layer : int
{
    BACKGROUND = 0,
    VISUAL_BG = 1,
    OBJECT = 2,
    VISUAL_FG = 3,
    FOREGROUND = 4,
    UI = 5,
};
```

Use `r.Clear()` to discard queued commands.

## Assets

`AssetManager` caches assets by path/key.

```cpp
Texture2D& player = BME.AM.getTexture("assets/player.png");
Font& font = BME.AM.getFont("assets/game.ttf");
Sound& jump = BME.AM.getSound("assets/jump.wav");
Music& music = BME.AM.getMusic("assets/theme.ogg");
Model& model = BME.AM.getModel("assets/model.glb");
Image& image = BME.AM.getImage("assets/sprite.png");
```

Create resources from an in-memory image:

```cpp
Image source = LoadImage("assets/generated.png");
Texture2D& texture = BME.AM.getTexture("generated", source);
Color* pixels = BME.AM.getImagePixels("generated-pixels", source);
```

Unload one resource or every cached resource:

```cpp
BME.AM.unloadTexture("assets/player.png");
BME.AM.unloadAssets();
```

With `USE_RAYMEDIA=ON`:

```cpp
MediaStream& video = BME.AM.getMedia("assets/movie.mp4");
```

## Input

The `Input` namespace combines keyboard and gamepad controls:

```cpp
if (Input::holdLeft())  player.x -= 100.0f * GetFrameTime();
if (Input::holdRight()) player.x += 100.0f * GetFrameTime();

if (Input::pressA()) interact();
if (Input::pressB()) jump();
if (Input::pressX()) openInventory();
```

| Purpose | Helpers |
|---|---|
| Hold direction | `holdUp`, `holdDown`, `holdLeft`, `holdRight` |
| Hold action | `holdA`, `holdB` |
| Press direction | `pressUp`, `pressDown`, `pressLeft`, `pressRight` |
| Press action | `pressA`, `pressB`, `pressX` |
| Mouse click | `Input::Lclick`, `Input::Rclick` |

Keyboard movement also includes raylib `KEY_A`, `KEY_D`, `KEY_W`, `KEY_S`.
Action `A` is `E` or Enter on keyboard; `B` is Space.

Convert mouse coordinates to the logical canvas:

```cpp
BME.mousepoint.UpdateMouse();

if (BME.mousepoint.MouseRec(buttonRectangle))
{
    // Mouse is inside buttonRectangle
}
```

Use `NavTick()` for throttled menu movement:

```cpp
float menuTimer = 0.0f;

if (NavTick(menuTimer, 0.15f) && Input::holdDown())
{
    selected++;
}
```

## Animation

The recommended animation API is `BME.animation`.

```cpp
BME.animation.addClip("walk",
{
    .texturePath = "assets/Walk.png",
    .first = 0,
    .last = 3,
    .framesPerRow = 4,
    .frameW = 32,
    .frameH = 32,
    .speed = 0.12f,
    .loop = true
});

BME.animation.Play("walk");
```

Update and draw it:

```cpp
void WorldScreen::Update()
{
    BME.animation.Update(GetFrameTime());
}

void WorldScreen::Draw(Renderer& r)
{
    r.Submit(Layer::OBJECT, [&]() {
        BME.animation.Draw({100, 100, 64, 64}, facingDirection);
    }, 100);
}
```

An `AnimClip` can use `customFrames` instead of a grid. `ForcePlay()` restarts a clip even if it is already playing.

Useful queries:

```cpp
BME.animation.current();
BME.animation.isFinished();
BME.animation.getCurrentFrame();
BME.animation.getFrame();
BME.animation.getCurrentClip();
BME.animation.getClipInfo("walk");
```

The older `BME.Anim`/`anim_values` API remains available but is not recommended for new code.

## TMX tilemaps

Load a Tiled TMX or XML map:

```cpp
Tilemap levelMap;

levelMap.LoadTMX("assets/BME-default.tmx",
                 "assets/",
                 Layer::VISUAL_BG);

levelMap.DrawTMX(r);
```

At runtime:

```cpp
levelMap.destroyTile(4, 6, Layer::VISUAL_BG, MapType::VISUAL);
levelMap.setTile(3, 6, 1, Layer::VISUAL_BG, MapType::VISUAL);
levelMap.updateCache(3, 6, Layer::VISUAL_BG, MapType::VISUAL);
```

Helpers:

```cpp
levelMap.getMap(MapType::COLLISION);
levelMap.getTileLayer(MapType::COLLISION, Layer::OBJECT);
levelMap.getObjectGroup("triggers");
levelMap.getMapWidth();
levelMap.getMapHeight();
levelMap.buildTMXDrawCache();
```

Map types are `COLLISION`, `VISUAL`, and `OBJECT`. Tile coordinates use tile-grid coordinates rather than pixels.

## MadokaScript

Load a script and configure substitutions/faces:

```cpp
BME.madloader.FLoad("assets/msg.mad");
BME.EUtils.madSetString("name", "EisenW");

BME.FaceSM.texture = BME.AM.getTexture("assets/face.png");
BME.FaceSM.registerFace("EisenW", {0, 0, 16, 16});
```

Minimal dialogue script:

```text
int tile = 16;

DIALOGUES {
    interact {
        id = 1;
        next = 0;
        once = false;
        rect = [(4 * tile, 6 * tile, tile, tile, "down")];
        speaker = "<name>";
        sprite = "EisenW";
        lines = ["Welcome, <name>.",
                 "<cs:YELLOW>Second page<ce>"];
    }
}
```

Check automatic or interaction triggers:

```cpp
Rectangle player = {playerX, playerY, 16, 16};

BME.EUtils.checkAutoDialogue(player);

if (Input::pressA())
{
    BME.EUtils.checkInteractDialogue(player, Direction::DOWN);
}
```

`once = true` prevents a trigger rectangle from firing repeatedly; `once = false` allows it to fire again.

Valid interaction directions are `"up"`, `"down"`, `"left"`, `"right"`, and `"any"`.

Dialogue options:

```text
option = [
    ("North gate", 2),
    ("East gate", 3)
];
```

The option next ID is returned by:

```cpp
int next = BME.TB.getSelectedNext();
BME.TB.HandleTB();
```

For complete script syntax, see `madokascript-BME-docs.md`.

## Text boxes

Start a textbox with colored words:

```cpp
std::vector<std::vector<ColoredWord>> pages = {
    {
        {"Hello", RED},
        {"world", WHITE}
    }
};

BME.TB.Start(pages,
             "Guide",
             false,
             {},
             {},
             TextBoxConfig{},
             OptionsConfig{});
```

Build pages from a raw string:

```cpp
std::string raw = "Find the <cs:YELLOW>gold key<ce>.";
BME.TB.Start(BME.EUtils.processString(raw), "Guide");
```

Useful calls:

```cpp
BME.TB.Update(GetFrameTime());
BME.TB.Draw(r);
BME.TB.isActive();
BME.TB.HandleTB();
BME.TB.setOptions(options);
BME.TB.getSelectedNext();
```

Example textbox configuration:

```cpp
TextBoxConfig config = {
    .box = {16, 340, 608, 124},
    .padding = 8,
    .spacing = 2,
    .fontSize = 20,
    .waitFrames = 10,
    .wordDelay = 0.08f,
    .defaultColor = WHITE,
    .borderColor = WHITE,
    .bgColor = BLACK,
    .promptColor = WHITE,
    .slice = {.active = false}
};
```

Nine-slice:

```cpp
config.slice.texture = BME.AM.getTexture("assets/textboxnslice.png");
config.slice.active = true;

float w = config.slice.texture.width;
float h = config.slice.texture.height;

config.slice.npatch = {
    {0, 0, w, h},
    16, 16, 16, 16,
    NPATCH_NINE_PATCH
};
```

## Save files

Primitive values must be read in the same order they are written:

```cpp
if (BME.SAVE.openSave("save.dat"))
{
    BME.SAVE.writeInt(health);
    BME.SAVE.writeFloat(playerX);
    BME.SAVE.writeBool(hasKey);
    BME.SAVE.writeString(playerName);
    BME.SAVE.close();
}

if (BME.SAVE.openLoad("save.dat"))
{
    health = BME.SAVE.readInt();
    playerX = BME.SAVE.readFloat();
    hasKey = BME.SAVE.readBool();
    playerName = BME.SAVE.readString();
    BME.SAVE.close();
}
```

Save and load MadokaScript state in a matching order:

```cpp
FILE* file = fopen("save.dat", "wb");
BME.madloader.saveDialogueState(file);
BME.madloader.saveInteractableState(file);
fclose(file);

file = fopen("save.dat", "rb");
BME.madloader.loadDialogueState(file);
BME.madloader.loadInteractableState(file);
fclose(file);
```

## Window and canvas scaling

Add a logical canvas:

```cpp
int canvasIndex = BME.DM.addCanvas("gamecanvas", 640, 480);
const RenderTexture2D& canvas = BME.DM.getCanvas(canvasIndex);
```

Render to it:

```cpp
BeginTextureMode(canvas);
ClearBackground(BLACK);
// Draw logical canvas content
EndTextureMode();
```

Scale it after window resize and display it:

```cpp
if (IsWindowResized())
{
    BME.DM.scaleWindow(canvasIndex);
}

BME.DM.drawCanvasOnScreen(canvasIndex);
```

Useful display getters:

```cpp
BME.DM.getScale();
BME.DM.getFit();
BME.DM.getOffsetX();
BME.DM.getOffsetY();
BME.DM.getCanvasWidth(canvasIndex);
BME.DM.getCanvasHeight(canvasIndex);
BME.DM.getCanvasIndex("gamecanvas");
BME.DM.getCanvasCount();
```

Set `PIXEL_PERFECT` in `display_manager.hpp` to use integer scaling.

## Pixel and meter collision

Alpha-aware pixel collision:

```cpp
Image& image = BME.AM.getImage("assets/mask.png");
Color* pixels = BME.AM.getImagePixels("assets/mask.png");

bool hitPoint = BME.pxCollision.PixelCollidePoint(
    pixels, image.width, image.height, imagePosition, point);

bool hitRect = BME.pxCollision.PixelCollideRec(
    pixels, image.width, image.height, imagePosition, player);
```

With Box2D enabled:

```cpp
float meters = toMeters(32.0f);
float pixels = toPixels(1.0f);
```

## API index

| Area | Primary type | Common API |
|---|---|---|
| Assets | `AssetManager` | `getTexture`, `getFont`, `getSound`, `getMusic`, `getImage`, `unloadAssets` |
| Display | `DisplayManager` | `addCanvas`, `getCanvas`, `scaleWindow`, `drawCanvasOnScreen` |
| Input | `Input`, `Mpoint` | `hold*`, `press*`, `Lclick`, `Rclick`, `UpdateMouse` |
| Animation | `AnimController` | `addClip`, `Play`, `ForcePlay`, `Update`, `Draw` |
| Rendering | `Renderer` | `Submit`, `SubmitTexture`, `RenderLayers`, `Clear` |
| Screens | `ScreenManager` | `add`, `switchTo`, `InitAll`, `Update`, `Draw` |
| Tilemaps | `Tilemap` | `LoadTMX`, `DrawTMX`, `getTileLayer`, `destroyTile`, `setTile` |
| Dialogues | `MadLoader`, `EngineUtils` | `FLoad`, `checkAutoDialogue`, `checkInteractDialogue`, `madSetString` |
| Text | `TextBox` | `Start`, `Update`, `Draw`, `setOptions`, `HandleTB` |
| Saves | `SaveManager` | `openSave`, `openLoad`, primitive write/read methods |
| Pixel collision | `PixelCollision` | `PixelCollidePoint`, `PixelCollideRec` |
