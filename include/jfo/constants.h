#include "../falltree/engine.h"

#ifndef JFO_CONSTANTS_H
#define JFO_CONSTANTS_H

#define MAX_MEMS 3

game jfo;

unsigned long t = 0;

scene titlescn;
scene mainscn;

object origin;


object title_menu_bg;

object shoura;
object mother;
object marrin;


object member_select;

object inventory_bg;

object inventory_info_bg;
object inventory_info;
object inventory_slots[12];

object spells_bg;

int current_room = -1;

bool seen_intro = false;
bool seen_mother_greet = false;
bool seen_marrin_greet = false;

bool seen_ceremony = false;

bool seen_bruce_encounter = false;


object overlay;


bool in_dialogue = false;
char dialogue[88] = "";
object txtbox;
object speaker;
object txt;


int max_speed = 1;
bool can_move = true;


typedef struct {
    unsigned char id;
    char name[16];

    object obj;
    
    unsigned char hp;
    unsigned char pw;

    bool magic;

    unsigned char spellc;
    char spells[6];

    int cooldown;
    int spell_cd;
} *member;

int itemc = 0;
char inventory[12] = { 0 };

list party;

vec2 get_facevec(int mul) {
    switch (animated_sprite_get_frame(shoura) / 4) {
        case 0: return (vec2) { .x = 0, .y = mul };
        case 1: return (vec2) { .x = -mul, .y = 0 };
        case 2: return (vec2) { .x = 0, .y = -mul };
        case 3: return (vec2) { .x = mul, .y = 0 };
    }
}

member get_nearest_member(member exc, vec2 pos) {
    float least = -1.0f;
    int id = 0;

    for (int i = 0; i < party->len; i++) {
        member mem = (member)list_get_elem(party, i);

        if (mem != exc) {
            float basex = mem->obj->transform.pos.x - pos.x;
            float basey = mem->obj->transform.pos.y - pos.y;

            float dist = sqrt(basex*basex + basey*basey);

            if (dist < least || least == -1.0f) {
                least = dist;
                id = i;
            }
        }
    }

    return (member)list_get_elem(party, id);
}

void freeze() {
    can_move = false;

    shoura->vel.x = 0;
    shoura->vel.y = 0;
}


bool in_battle = false;

list projectiles;

#endif