# Falltree Game Engine

Falltree is a game engine designed in the process of developing Journey for Obera. It uses a CPU-based rendering system and currently only supports 2D functionality. 3D can theoretically be implemented, but this will be fully supported in the second major release of the game engine.

## Basic Game Script

Here, we have a basic game program using Falltree, along with comments explaining what's happening:

```c
#include "engine.h" // This will obviously vary depending on your includePath, but here it's simplified

game exampleGame; // Falltree game struct

image someImage; // An 'image' is a type of asset that can be loaded by 'register_asset', which loads an asset from a path, adds it to the game's asset manager, which will free all allocated assets during cleanup, and returns the asset


scene mainScene; // A game can have multiple scenes, each of which has its own object tree. Scenes can be switched between.


void game_tick(game gm, enum EVENT_PHASE phase) { // phase can be either PRE - before ticking happens, or POST - after ticking happens.
    if (phase == POST)
        printf("A game tick has occurred!\n");
}

int main() {
    exampleGame = game_init("Example Game", 320, 180, 2); // game's constructor is (char *name, int width, int height, int pixelScale)
    exampleGame->tick = game_tick; // The game struct MUST have a tick function set, unlike objects

    someImage = register_asset(exampleGame, IMAGE, "someImage.png"); // Here we see 'register_asset' in action. It takes (game gm, enum ASSET_TYPE type, char *path)


    mainScene = scene_init();


    // Finally, the meat of the engine - objects! These are elaborated on in the 'objects' section.
    object someSprite = object_init(SPRITE, someImage);

    // Set the object's position
    someSprite->transform.pos = (vec2) {
        .x = 64,
        .y = 32
    };

    // Add the object to our scene
    scene_add_object(mainScene, someSprite);

    // Remember to add your scene to the game!
    game_add_scene(exampleGame, mainScene);


    // Finally, now that everything is set up, we can start the main loop.
    game_start(exampleGame);

    return 0;
}
```

You probably have a lot of questions about this - they will be answered below.

## Assets

Assets are just what they sound like - resources your game uses. They can be one of the following types:

- image
- tileset
- tilemap
- shape
- font

An asset can be loaded by the 'register_asset' function, which loads the asset and adds it to the game's asset manager to be freed at exit.

## Objects

