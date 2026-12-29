#include "constants.h"
#include "assets.h"

#ifndef JFO_ITEM_H
#define JFO_ITEM_H

enum ITEM_TYPE {
    CONSUMABLE = 0,
    MATERIAL = 1,
    USABLE = 2
};

typedef struct item item;

typedef struct {
    char health;
} consumable_data;

typedef void (*item_use_func)(item);
typedef struct {
    item_use_func use;
} usable_data;

typedef union {
    consumable_data consumable_data;
    usable_data usable_data;
} item_data;

struct item {
    int id;

    enum ITEM_TYPE type;

    char *name;
    char *desc;
    image img;

    item_data data;
};

char info[64] = { 0 };


#define ITEMC 2
item itemreg[ITEMC];

static member choose_member() {
    member_select->visible = true;

    member mem;
    while (mem == NULL) {
        for (int i = 0; i < party->len; i++) {
            object slot = (object)object_get_flag(member_select, i);

            if (
                jfo->mouse.x >= slot->transform.pos.x &&
                jfo->mouse.x <= slot->transform.pos.x+16 &&
                jfo->mouse.y >= slot->transform.pos.y &&
                jfo->mouse.y <= slot->transform.pos.y+16 &&
                jfo->mouse.button == 0
            ) {
                mem = (member)list_get_elem(party, i);
            }
        }
    }

    member_select->visible = false;

    return mem;
}

void init_inventory() {
    itemreg[0] = (item) {
        .id = 0,

        .type = CONSUMABLE,
        .name = "Apple",
        .desc = "A juicy fruit\nanyone can enjoy.",
        .img = img_apple,
        
        .data = (consumable_data) {
            .health = 3
        }
    };
    itemreg[1] = (item) {
        .id = 1,

        .type = MATERIAL,
        .name = "Rock",
        .desc = "A rock.",
        .img = img_rock
    };

    member_select = object_init(jfo, SPRITE, img_member_select);
    member_select->visible = false;
    
    object select_text = object_init(jfo, TEXT, fnt_default, "Select");
    object_add_child(member_select, select_text);

    for (int i = 0; i < 3; i++) {
        object mem_slot = object_init(jfo, SPRITE, NULL);

        object_add_flag(member_select, mem_slot, STATIC);
        object_add_child(member_select, mem_slot);
    }


    inventory_bg = object_init(jfo, SPRITE, img_inventory_bg);

    inventory_bg->transform.pos = (vec2) {
        .x = 100,
        .y = 48
    };

    inventory_bg->zidx = 1;
    inventory_bg->visible = false;


    inventory_info_bg = object_init(jfo, SPRITE, img_info_bg);

    inventory_info_bg->transform.pos = (vec2) {
        .x = -32,
        .y = 62
    };
    
    inventory_info_bg->visible = true;

    inventory_info = object_init(jfo, TEXT, fnt_small, info, 20);
    inventory_info->transform.pos = (vec2) {
        .x = 12,
        .y = 12
    };

    object_add_child(inventory_info_bg, inventory_info);
    object_add_child(inventory_bg, inventory_info_bg);

    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 4; x++) {
            object slot = object_init(jfo, SPRITE, NULL);

            slot->visible = false;
            slot->transform.pos.x = x * 16 + 8;
            slot->transform.pos.y = y * 16 + 8;

            int *idx = (int*)malloc(sizeof(int));
            *idx = IDX(x, y, 4);

            object_add_flag(slot, idx, DYNAMIC);

            object_add_flag(inventory_bg, slot, STATIC);

            object_add_child(inventory_bg, slot);
        }
    }

    for (int i = 0; i < MAX_MEMS; i++) {
        object img = object_init(jfo, ANIMATED_SPRITE, NULL, 16, 16, 4, 4, 0, 0, 0, 0);
        img->transform.pos = (vec2) {
            .x = 4,
            .y = 4 + 20 * i
        };
        img->zidx = 1;

        img->visible = false;


        object hp_bg = object_init(jfo, RECT, 20, 4, 0xAAAAAAFF);
        hp_bg->transform.pos = (vec2) {
            .x = 20,
            .y = 3
        };

        object hp_bar = object_init(jfo, RECT, 20, 4, 0xFF0000FF);
        object_add_child(hp_bg, hp_bar);


        object pw_bg = object_init(jfo, RECT, 20, 4, 0xAAAAAAFF);
        pw_bg->transform.pos = (vec2) {
            .x = 20,
            .y = 9
        };
        pw_bg->visible = false;

        object pw_bar = object_init(jfo, RECT, 0, 4, 0x00FF00FF);
        object_add_child(pw_bg, pw_bar);


        object_add_flag(img, hp_bar, STATIC);
        object_add_flag(img, pw_bar, STATIC);
        object_add_flag(img, pw_bg, STATIC);

        object_add_child(img, hp_bg);
        object_add_child(img, pw_bg);

        object_add_flag(inventory_bg, img, STATIC);
        scene_add_object(mainscn, img);
    }

    scene_add_object(mainscn, inventory_bg);
}

void show_inventory() {
    freeze();
    
    for (int i = 0; i < 12; i++) {
        char id = inventory[i];

        object slot = (object)object_get_flag(inventory_bg, i);

        if (id != 0) {
            sprite_set_image(slot, itemreg[id - 1].img);
            slot->visible = true;
        } else
            slot->visible = false;
    }

    for (int i = 12; i < 12+MAX_MEMS; i++) {
        ((object)object_get_flag(inventory_bg, i))->visible = false;
    }

    for (int i = 0; i < party->len; i++) {
        member mem = (member)list_get_elem(party, i);

        object img = (object)object_get_flag(inventory_bg, 12+i);
        animated_sprite_set_image(img, mem->obj->type.animated_sprite->img);

        ((object)object_get_flag(img, 0))->type.rect->width = mem->hp;

        object pw_bar = (object)object_get_flag(img, 1);
        object pw_bg = (object)object_get_flag(img, 2);

        if (mem->magic) {
            pw_bar->type.rect->width = mem->pw;

            pw_bg->visible = true;
        } else
            pw_bg->visible = false;
        
        img->visible = true;
    }

    inventory_bg->visible = true;
}

void update_inventory() {
    bool selected = false;

    for (int i = 0; i < 12; i++) {
        object slot = (object)object_get_flag(inventory_bg, i);
        
        if (jfo->mouse.x >= slot->transform.pos.x + 100 && jfo->mouse.x <= slot->transform.pos.x + 116 && jfo->mouse.y >= slot->transform.pos.y + 48 & jfo->mouse.y <= slot->transform.pos.y + 64) {
            int idx = *(int*)object_get_flag(slot, 0);
            char id = inventory[idx];

            if (id != 0) {
                item itm = itemreg[id - 1];

                sprintf(info, "%s\n%s", itm.name, itm.desc);

                if (!selected) selected = true;

                if (jfo->mouse.button == 0) {
                    switch (itm.type) {
                        case CONSUMABLE: {
                            choose_member()->hp += itm.data.consumable_data.health;
                            inventory[idx] = 0;

                            break;
                        }
                        case USABLE: {
                            itm.data.usable_data.use(itm);
                            break;
                        }
                    }
                }
            }
        }
    }

    inventory_info_bg->visible = selected;
}

void hide_inventory() {
    can_move = true;

    for (int i = 12; i < 12+MAX_MEMS; i++) {
        ((object)object_get_flag(inventory_bg, i))->visible = false;
    }

    inventory_bg->visible = false;
}

#endif