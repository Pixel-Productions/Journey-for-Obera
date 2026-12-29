#include "../include/falltree/engine.h"
#include "../include/falltree/object.h"
#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../include/jfo/constants.h"
#include "../include/jfo/room.h"
#include "../include/jfo/assets.h"
#include "../include/jfo/character.h"
#include "../include/jfo/events.h"
#include "../include/jfo/save.h"
#include "../include/jfo/item.h"
#include "../include/jfo/battle.h"

const char *credits = "Journey for Obera\n\
\n\
-- Art --\n\
Main Artist ------------- p1xel12\n\
Cutscene Artist --------- ID_Rando\n\
Goog, Alien Dude -------- Lennox\n\
\n\
-- Development --\n\
Lead Developer ---------- p1xel12\n\
\n\
-- Music --\n\
Composer ---------------- p1xel12";

object obj_credits;


void setup_triggers() {
    if (!seen_mother_greet)  {
        create_cutscene_trigger(SHOURA_KITCHEN, 112, 80, 16, 16, mother_greet, mother);

        mother->transform.pos.x = 80;
        mother->transform.pos.y = 64;
    } else {
        mother->transform.pos.x = 96;
        mother->transform.pos.y = 48;
    }

    if (!seen_marrin_greet) create_cutscene_trigger(VILLAGE, 144, 160, 48, 16, marrin_greet, NULL);
    if (!seen_ceremony) create_cutscene_trigger(CEREMONY, 152, 124, 16, 16, mysterious_wind, NULL);

    if (!seen_bruce_encounter) {
        object bruce = object_init(jfo, ANIMATED_SPRITE, img_bruce, 16, 16, 4, 4, 0, 0, 0, 0);
        bruce->transform.pos = (vec2) {
            .x = 200,
            .y = 80
        };

        animated_sprite_set_frame(bruce, 12);

        room_add_object(BRUCE_ARENA, bruce);

        create_cutscene_trigger(BRUCE_ARENA, 160, 0, 16, 160, bruce_encounter, bruce);
    }
}

void button_tick(game gm, object obj) {
    if (gm->mouse.x >= obj->transform.pos.x &&
        gm->mouse.x <= obj->transform.pos.x + 8 * strlen(obj->type.text->string) &&
        gm->mouse.y >= obj->transform.pos.y &&
        gm->mouse.y <= obj->transform.pos.y + 8 &&
        overlay->visible == false &&
        gm->mouse.button == 0
    ) {
        switch (*(int*)object_get_flag(obj, 0)) {
            case 0: {
                load();

                setup_triggers();

                jfo->active_scene = 1;
                t = 0;

                break;
            }
            case 1: {
                remove(savepth);

                party_add_member(0, "Shoura", shoura, 20, 20, false, 0, NULL);
                set_room(0, 0, 0, false);

                setup_triggers();

                jfo->active_scene = 1;
                t = 0;

                break;
            }
            case 2: {
                overlay->type.rect->color = 0xFF;
                overlay->visible = true;
                obj_credits->visible = true;

                break;
            }
        }
    }
}

void exit_tick(game gm, object obj) {
    if (
        obj_credits->visible &&
        gm->mouse.x >= 20 &&
        gm->mouse.x <= 26 &&
        gm->mouse.y >= 34 &&
        gm->mouse.y <= 40 &&
        gm->mouse.button == 0
    ) {
        overlay->type.rect->color = 0;
        overlay->visible = false;

        obj_credits->visible = false;
    }
}


void shoura_tick(game gm, object obj) {
    if (can_move) {
        if (gm->keyboard['D'])
            obj->vel.x = CLAMP(obj->vel.x+1, -max_speed, max_speed);
        else if (gm->keyboard['A'])
            obj->vel.x = CLAMP(obj->vel.x-1, -max_speed, max_speed);
        else if (obj->vel.x != 0)
            obj->vel.x -= obj->vel.x > 0 ? 1 : -1;

        if (gm->keyboard['S'])
            obj->vel.y = CLAMP(obj->vel.y+1, -max_speed, max_speed);
        else if (gm->keyboard['W'])
            obj->vel.y = CLAMP(obj->vel.y-1, -max_speed, max_speed);
        else if (obj->vel.y != 0)
            obj->vel.y -= obj->vel.y > 0 ? 1 : -1;

        move_character(obj);
    }
    update_camera_pos();
}

void marrin_tick(game gm, object obj) {
    int ox = (shoura->transform.pos.x - shoura->vel.x*24) - obj->transform.pos.x;
    int oy = (shoura->transform.pos.y - shoura->vel.y*24) - obj->transform.pos.y;

    if ((shoura->vel.x != 0 || shoura->vel.y != 0) && abs(oy) > 1 && abs(ox) > 1) {
        obj->vel.x = NORMALIZE(ox);
        obj->vel.y = NORMALIZE(oy);
    } else {
        if (shoura->vel.x == 0)
            obj->vel.x = 0;
        if (shoura->vel.y == 0)
            obj->vel.y = 0;
    }

    move_character(obj);
}


void tick(game gm, enum EVENT_PHASE phase) {
    switch (phase) {
        case PRE: {
            t++;

            if (t == 1) {
                switch (gm->active_scene) {
                    case 0: {
                        sleep(1);

                        for (int i = 0; i < 9; i++) {
                            animated_sprite_set_frame(title_menu_bg, i);

                            switch (i) {
                                case 3: {
                                    object btn = object_init(jfo, TEXT, fnt_small, "Continue");

                                    btn->transform.pos.x = 22;
                                    btn->transform.pos.y = 79;
                                    btn->tick = button_tick;
                                    btn->zidx = 1;

                                    int *id = (int*)malloc(sizeof(int));
                                    *id = 0;
                                    object_add_flag(btn, id, DYNAMIC);

                                    scene_add_object(titlescn, btn);
                                    break;
                                }
                                case 5: {
                                    object btn = object_init(jfo, TEXT, fnt_small, "New Game");
                                    
                                    btn->transform.pos.x = 22;
                                    btn->transform.pos.y = 95;
                                    btn->tick = button_tick;
                                    btn->zidx = 1;

                                    int *id = (int*)malloc(sizeof(int));
                                    *id = 1;
                                    object_add_flag(btn, id, DYNAMIC);

                                    scene_add_object(titlescn, btn);
                                    break;
                                }
                                case 6: {
                                    object btn = object_init(jfo, TEXT, fnt_small, "Credits");
                                    
                                    btn->transform.pos.x = 22;
                                    btn->transform.pos.y = 111;
                                    btn->tick = button_tick;
                                    btn->zidx = 1;

                                    int *id = (int*)malloc(sizeof(int));
                                    *id = 2;
                                    object_add_flag(btn, id, DYNAMIC);

                                    scene_add_object(titlescn, btn);
                                    break;
                                }
                            }

                            usleep(50000);
                        }

                        break;
                    }
                    case 1: {
                        if (!seen_intro) intro();

                        break;
                    }
                }
            }

            if (gm->keyboard[KEY_ESCAPE]) {
                if (inventory_bg->visible)
                    hide_inventory();
                else if (spells_bg->visible)
                    close_spellbook();
            }

            if (gm->keyboard['Q'] && !spells_bg->visible)
                show_inventory();

            if (gm->keyboard['E'] && !inventory_bg->visible && seen_ceremony)
                open_spellbook();

            if (inventory_bg->visible) update_inventory();

            if (in_battle) {
                tick_battle();
            }

            for (int i = 0; i < party->len; i++) {
                member mem = (member)list_get_elem(party, i);

                if (mem->spell_cd > 0)
                    mem->spell_cd--;
            }


            if (gm->keyboard['T']) save();

            break;
        }
        case POST: {

            break;
        }
    }
}


int main() {
    jfo = game_init("Journey for Obera", 280, 160, 4);

    GLFWimage *cursor = (GLFWimage*)malloc(sizeof(*cursor));

    unsigned int channels;
    cursor->pixels = stbi_load("assets/textures/cursor.png", &cursor->width, &cursor->height, &channels, STBI_rgb_alpha);

    glfwSetCursor(jfo->win, glfwCreateCursor(cursor, 0, 0));
    

    party = list_init();
    projectiles = list_init();

    init_savesys();
    load_assets();

    titlescn = scene_init();
    mainscn = scene_init();

    init_inventory();
    init_spells();

    origin = object_init(jfo, ORIGIN, 0, 0);
    scene_add_object(mainscn, origin);

    overlay = object_init(jfo, RECT, 280, 160, 0);
    overlay->zidx = 2;
    overlay->visible = false;

    scene_add_object(mainscn, overlay);
    scene_add_object(titlescn, overlay);


    object title = object_init(jfo, SPRITE, img_title_bg);
    scene_add_object(titlescn, title);

    title_menu_bg = object_init(jfo, ANIMATED_SPRITE, img_title_menu, 96, 80, 10, 1, 0, 0, 0, 0);
    title_menu_bg->transform.pos.x = 16;
    title_menu_bg->transform.pos.y = 64;
    scene_add_object(titlescn, title_menu_bg);

    obj_credits = object_init(jfo, TEXT, fnt_small_white, credits, 40);

    obj_credits->transform.pos = (vec2) {
        .x = 20,
        .y = 44
    };

    obj_credits->zidx = 3;
    obj_credits->visible = false;

    object credits_exit = object_init(jfo, TEXT, fnt_default_white, "<", 1);
    credits_exit->transform.pos = (vec2) {
        .x = 0,
        .y = -10
    };

    credits_exit->tick = exit_tick;

    object_add_child(obj_credits, credits_exit);
    scene_add_object(titlescn, obj_credits);


    shoura = object_init(jfo, ANIMATED_SPRITE, img_shoura, 16, 16, 4, 4, 0, 0, 0, 0);
    shoura->transform.pos.x = 132;
    shoura->transform.pos.y = 72;
    shoura->tick = shoura_tick;
    shoura->zidx = 2;
    object_add_collision_shape(shoura, shp_half_slim);

    marrin = object_init(jfo, ANIMATED_SPRITE, img_marrin, 16, 16, 4, 4, 0, 0, 0, 0);
    marrin->transform.pos.x = 176;
    marrin->transform.pos.y = 16;
    marrin->zidx = 1;
    marrin->tick = marrin_tick;
    object_add_collision_shape(marrin, shp_full);


    rooms[SHOURA_ROOM] = room_init(ts_house, tm_shoura_room);
    rooms[SHOURA_HALLWAY] = room_init(ts_house, tm_shoura_hallway);
    rooms[SHOURA_KITCHEN] = room_init(ts_house, tm_shoura_kitchen);
    rooms[VILLAGE] = room_init(ts_overworld, tm_village);
    rooms[CEREMONY] = room_init(ts_overworld, tm_ceremony);
    rooms[BRUCE_ARENA] = room_init(ts_overworld, tm_bruce_arena);

    room_add_warps(SHOURA_ROOM, 1,   3, 8, 1, 1, SHOURA_HALLWAY, 8, 3);
    room_add_warps(SHOURA_HALLWAY, 2,   8, 2, 1, 1, SHOURA_ROOM, 3, 7,   0, 3, 1, 1, SHOURA_KITCHEN, 7, 5);
    room_add_warps(SHOURA_KITCHEN, 2,   8, 5, 1, 1, SHOURA_HALLWAY, 1, 3,   4, 8, 1, 1, VILLAGE, 5, 16);
    room_add_warps(VILLAGE, 2,   5, 15, 1, 1, SHOURA_KITCHEN, 4, 7,   11, 0, 1, 1, CEREMONY, 9, 15);
    room_add_warps(CEREMONY, 2,   9, 16, 1, 1, VILLAGE, 11, 1,   19, 8, 1, 5, BRUCE_ARENA, 1, 5);
    room_add_warps(BRUCE_ARENA, 1,   0, 5, 1, 1, CEREMONY, 18, 8);


    object blanket = object_init(jfo, SPRITE, img_shoura_blanket);
    blanket->transform.pos.x = 64;
    blanket->transform.pos.y = 49;
    blanket->zidx = 3;
    room_add_object(SHOURA_ROOM, blanket);

    mother = object_init(jfo, ANIMATED_SPRITE, img_mother, 16, 16, 4, 4, 0, 0, 0, 0);
    mother->zidx = 1;
    object_add_collision_shape(mother, shp_full);
    room_add_object(SHOURA_KITCHEN, mother);

    object pedestal = object_init(jfo, SPRITE, img_pedestal);
    pedestal->transform.pos.x = 152;
    pedestal->transform.pos.y = 108;
    pedestal->zidx = 1;
    object_add_collision_shape(pedestal, shp_full);
    room_add_object(CEREMONY, pedestal);


    txtbox = object_init(jfo, SPRITE, img_dialogue_bg);
    txtbox->transform.pos.x = 12;
    txtbox->transform.pos.y = 92;
    txtbox->zidx = 3;
    txtbox->visible = false;
    scene_add_object(mainscn, txtbox);

    speaker = object_init(jfo, ANIMATED_SPRITE, NULL, 32, 32, 12, 1, 0, 0, 0, 0);
    speaker->transform.pos.x = 16;
    speaker->transform.pos.y = 16;
    speaker->visible = false;
    object_add_child(txtbox, speaker);

    txt = object_init(jfo, TEXT, fnt_default, dialogue, 22);
    txt->transform.pos.x = 64;
    txt->transform.pos.y = 16;
    txt->visible = false;
    object_add_child(txtbox, txt);


    game_add_scene(jfo, titlescn);
    game_add_scene(jfo, mainscn);

    if (access(savepth, F_OK) == 0)
        jfo->active_scene = 0;
    else {
        struct stat s;
        if (stat(savedir, &s) == -1)
            mkdir(savedir, 0700);

        party_add_member(0, "Shoura", shoura, 20, 20, false, 0, NULL);
        set_room(0, 0, 0, false);

        setup_triggers();

        jfo->active_scene = 1;
    }


    jfo->tick = tick;
    game_start(jfo);

    for (int i = 0; i < ROOMS; i++) {
        room rm = rooms[i];
        free_object(rm);

        free(rm);
    }

    free_list(projectiles);

    for (int i = 0; i < party->len; i++)
        party_remove_member(i);

    free_list(party);

    free(cursor);
    
    return 0;
}