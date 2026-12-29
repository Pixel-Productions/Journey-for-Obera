#include <math.h>
#include "../falltree/engine.h"
#include "assets.h"
#include "constants.h"

#ifndef JFO_SPELL_H
#define JFO_SPELL_H

enum SPELL_USE_TYPE {
    EV = 0,
    BO = 1
};

enum SPELL_LOCATION_TYPE {
    PEACE = 0,
    BATTLE = 1
};

typedef void (*spell_use_func)(game, member, enum SPELL_LOCATION_TYPE);

typedef struct {
    unsigned char id;

    char *name;

    enum SPELL_USE_TYPE type;

    unsigned char pd;
    spell_use_func use;
} spell;

static void EVfireball1(game gm, member caster, enum SPELL_LOCATION_TYPE type) {
    list_add_elem(
        projectiles,
        spawn_particle(
            mainscn,
            img_particle_fireball,
            -1,
            (vec2) {
                .x = caster->obj->transform.pos.x + 4,
                .y = caster->obj->transform.pos.y + 4
            },
            get_facevec(2)
        )
    );
}

static void EVheal1(game gm, member caster, enum SPELL_LOCATION_TYPE type) {
    member mem = get_nearest_member(caster, caster->obj->transform.pos);

    spawn_particle(
        mainscn,
        img_particle_heal,
        12,
        (vec2) {
            .x = mem->obj->transform.pos.x + 4,
            .y = mem->obj->transform.pos.y + 4
        },
        (vec2) { .x = 0, .y = -1 }
    );

    mem->hp = MIN(mem->hp + 5, 20);
}

static void BOconduct1(game gm, member caster, enum SPELL_LOCATION_TYPE type) {
    if (type == PEACE) printf("How the fuck\n");

    printf("This text will always print\n");
}

spell spellreg[] = {
    {
        .id = 0,
        .name = "Fireball I",

        .type = EV,
        .pd = 5,
        .use = EVfireball1
    },
    {
        .id = 1,
        .name = "Heal I",

        .type = EV,
        .pd = 4,
        .use = EVheal1
    },
    {
        .id = 0,
        .name = "Conduct I",
        
        .type = BO,
        .pd = 7,
        .use = BOconduct1
    }
};

object spells_name;

object ev;
object bo;


void member_add_spell(member mem, int id) {
    mem->spells[mem->spellc] = id;
    mem->spellc++;
}


static void update_spellbook() {
    int id = *(int*)object_get_flag(spells_bg, 0);

    member mem = (member)list_get_elem(party, id);
    text_set_string(spells_name, mem->name);

    for (int i = 0; i < MAX_MEMS; i++) {
        ((object)object_get_flag(ev, i))->visible = false;
        ((object)object_get_flag(bo, i))->visible = false;
    }

    int evi = 0;
    int boi = 0;

    for (int i = 0; i < mem->spellc; i++) {
        spell spl = spellreg[mem->spells[i]];

        switch (spl.type) {
            case EV: {
                object line = (object)object_get_flag(ev, evi);

                line->visible = true;

                text_set_string(line, spl.name);
                *(int*)object_get_flag(line, 0) = spl.id;
                evi++;

                break;
            }
            case BO: {
                object line = (object)object_get_flag(bo, boi);

                line->visible = true;

                text_set_string(line, spl.name);
                *(int*)object_get_flag(line, 0) = spl.id;
                boi++;

                break;
            }
        }
    }


    for (int i = 0; i < MAX_MEMS; i++) ((object)object_get_flag(spells_bg, i + 1))->visible = false;

    for (int i = 0; i < party->len; i++) {
        member mem = (member)list_get_elem(party, i);

        if (mem->magic) {
            object tab = (object)object_get_flag(spells_bg, mem->id + 1);

            object label = (object)object_get_flag(tab, 1);
            animated_sprite_set_image(label, mem->obj->type.animated_sprite->img);

            tab->visible = true;
        }
    }
}

static void tab_tick(game gm, object obj) {
    if (
        obj->visible &&
        gm->mouse.x >= obj->transform.pos.x + 36 &&
        gm->mouse.x <= obj->transform.pos.x + 60 &&
        gm->mouse.y >= obj->transform.pos.y + 16 &&
        gm->mouse.y <= obj->transform.pos.y + 32 &&
        gm->mouse.button == 0
    ) {
        *(int*)object_get_flag(spells_bg, 0) = *(int*)object_get_flag(obj, 0);

        update_spellbook();
    }
}


void close_spellbook() {
    can_move = true;

    spells_bg->visible = false;
}

static void ev_spell_tick(game gm, object obj) {
    member mem = (member)list_get_elem(party, *(int*)object_get_flag(spells_bg, 0));

    if (
        spells_bg->visible &&
        gm->mouse.x >= obj->transform.pos.x + 16 + 36 &&
        gm->mouse.x <= obj->transform.pos.x + 88 + 36 &&
        gm->mouse.y >= obj->transform.pos.y + 40 + 16 &&
        gm->mouse.y <= obj->transform.pos.y + 46 + 16 &&
        gm->mouse.button == 0 &&
        mem->spell_cd == 0 &&
        mem->pw > 0
    ) {
        close_spellbook();

        spell spl = spellreg[*(int*)object_get_flag(obj, 0)];

        spl.use(gm, (member)list_get_elem(party, 0), (enum SPELL_LOCATION_TYPE)in_battle);
        mem->spell_cd = 300;

        mem->pw -= spl.pd;
    }
}

static void bo_spell_tick(game gm, object obj) {
    member mem = (member)list_get_elem(party, *(int*)object_get_flag(spells_bg, 0));
    if (
        spells_bg->visible &&
        gm->mouse.x >= obj->transform.pos.x + 112 + 36 &&
        gm->mouse.x <= obj->transform.pos.x + 184 + 36 &&
        gm->mouse.y >= obj->transform.pos.y + 24 + 16 &&
        gm->mouse.y <= obj->transform.pos.y + 30 + 16 &&
        gm->mouse.button == 0 &&
        mem->spell_cd == 0 &&
        mem->pw > 0
    ) {
        close_spellbook();

        spell spl = spellreg[*(int*)object_get_flag(obj, 0)];

        spl.use(gm, (member)list_get_elem(party, 0), (enum SPELL_LOCATION_TYPE)in_battle);
        mem->spell_cd = 300;

        mem->pw -= spl.pd;
    }
}

void init_spells() {
    spells_bg = object_init(jfo, SPRITE, img_spellbook);
    spells_bg->zidx = 1;

    spells_bg->transform.pos = (vec2) {
        .x = 36,
        .y = 16
    };
    spells_bg->visible = false;

    spells_name = object_init(jfo, TEXT, fnt_default, NULL, 10);
    spells_name->transform.pos = (vec2) {
        .x = 16,
        .y = 24
    };

    object_add_child(spells_bg, spells_name);
    
    ev = object_init(jfo, TEXT, fnt_default, "EV", 10);
    ev->transform.pos = (vec2) {
        .x = 16,
        .y = 40
    };

    bo = object_init(jfo, TEXT, fnt_default, "BO", 10);
    bo->transform.pos = (vec2) {
        .x = 112,
        .y = 24
    };

    for (int i = 0; i < MAX_MEMS; i++) {
        object evlb = object_init(jfo, TEXT, fnt_small, NULL, 12);

        int *evid = (int*)malloc(sizeof(int));
        *evid = i;

        object_add_flag(evlb, evid, DYNAMIC);

        evlb->transform.pos = (vec2) {
            .x = 0,
            .y = i * 6 + 8
        };
        evlb->visible = false;

        evlb->tick = ev_spell_tick;

        object_add_flag(ev, evlb, STATIC);
        object_add_child(ev, evlb);

        object bolb = object_init(jfo, TEXT, fnt_small, NULL, 12);

        int *boid = (int*)malloc(sizeof(int));
        *boid = i;

        object_add_flag(bolb, boid, DYNAMIC);

        bolb->transform.pos = (vec2) {
            .x = 0,
            .y = i * 6 + 8
        };
        bolb->visible = false;

        bolb->tick = bo_spell_tick;
        
        object_add_flag(bo, bolb, STATIC);
        object_add_child(bo, bolb);
    }

    object_add_child(spells_bg, ev);
    object_add_child(spells_bg, bo);

    int *id = (int*)malloc(sizeof(int));
    *id = 0;

    object_add_flag(spells_bg, id, DYNAMIC);

    for (int i = 0; i < MAX_MEMS; i++) {
        object tab = object_init(jfo, SPRITE, img_book_tab);

        tab->visible = false;
        tab->transform.pos = (vec2) {
            .x = -12,
            .y = 24 + i * 24
        };

        int *tid = (int*)malloc(sizeof(int));
        *tid = i;

        object_add_flag(tab, tid, DYNAMIC);

        object label = object_init(jfo, ANIMATED_SPRITE, NULL, 16, 16, 4, 4, 0, 0, 0, 0);
        label->transform.pos = (vec2) {
            .x = 4,
            .y = 2
        };

        object_add_flag(tab, label, STATIC);
        object_add_child(tab, label);

        tab->tick = tab_tick;

        object_add_flag(spells_bg, tab, STATIC);
        object_add_child(spells_bg, tab);
    }

    scene_add_object(mainscn, spells_bg);
}


void open_spellbook() {
    freeze();
    update_spellbook();

    spells_bg->visible = true;
}

#endif