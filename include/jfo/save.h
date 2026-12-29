#include <sys/stat.h>
#include <sys/types.h>
#include "constants.h"
#include "room.h"
#include "party.h"

#pragma once

const char savenm[] = "save.jfo";
char savedir[500];
char savepth[512];

//               Flags  Inventory  Member Count
#define SAVE_SZ (64+    12+        1)
//               Member ID  Name  Position       HP and PW  Magic?     Spell Count  Spell IDs  
#define MEM_SZ  (1+         16+   2*sizeof(int)+ 2+         1+         1+           6)

void init_savesys() {
    #ifdef __linux__
        sprintf(savedir, "%s/.local/share/jfo", getenv("HOME"));
    #elif defined(_WIN32)
        sprintf(savedir, "%s/AppData/Local/jfo", getenv("userprofile"));
    #endif

    sprintf(savepth, "%s/%s", savedir, savenm);
}


int getint(unsigned char *arr, int i) {
    return arr[i] | arr[i+1] << 8 | arr[i+2] << 16 | arr[i+3] << 24;
}

void putint(unsigned char *arr, int i, int val) {
    arr[i] = val;
    arr[i+1] = val >> 8 & 0xFF;
    arr[i+2] = val >> 16 & 0xFF;
    arr[i+3] = val >> 24 & 0xFF;
}

void save() {
    const size_t size = SAVE_SZ + party->len*MEM_SZ;

    unsigned char data[size];
    memset(data, 0, size);

    data[0] = current_room;

    data[1] = seen_intro;
    data[2] = seen_mother_greet;
    data[3] = seen_marrin_greet;
    data[4] = seen_ceremony;
    data[5] = seen_bruce_encounter;

    for (int i = 0; i < 12; i++)
        data[65 + i] = inventory[i];

    data[77] = party->len;
    for (int i = 0; i < party->len; i++) {
        const int offset = i * MEM_SZ;

        member mem = (member)list_get_elem(party, i);

        data[78+offset] = mem->id;

        memcpy(data + 79 + offset, mem->name, 16);

        putint(data, 95 + offset, mem->obj->transform.pos.x);
        putint(data, 99 + offset, mem->obj->transform.pos.y);

        data[103 + offset] = mem->hp;
        data[104 + offset] = mem->pw;

        data[105 + offset] = mem->magic;
        
        data[106 + offset] = mem->spellc;
        for (int j = 0; j < mem->spellc; j++) {
            data[106 + j + offset] = mem->spells[j];
        }
    }

    FILE *savefl = fopen(savepth, "wb");
    fwrite(data, 1, size, savefl);
    fclose(savefl);
}


// Get a character's object and apply an offset.
static object get_char_offset(unsigned char id, int x, int y) {
    object obj;

    switch (id) {
        case 0: obj = shoura; break;
        case 1: obj = marrin; break;
    }

    obj->transform.pos.x = x;
    obj->transform.pos.y = y;

    return obj;
}

void load() {
    FILE *saver = fopen(savepth, "rb");

    char memc;

    fseek(saver, 77, SEEK_SET);
    fread(&memc, 1, 1, saver);
    rewind(saver);

    unsigned char data[SAVE_SZ + memc*MEM_SZ];

    fread(data, 1, SAVE_SZ + memc*MEM_SZ, saver);
    fclose(saver);

    set_room(data[0], 0, 0, false);

    seen_intro = data[1];
    seen_mother_greet = data[2];
    seen_marrin_greet = data[3];
    seen_ceremony = data[4];
    seen_bruce_encounter = data[5];

    memcpy(inventory, data + 65, 12);

    for (int i = 0; i < memc; i++) {
        const int offset = i*MEM_SZ;

        party_add_member(
            data[78+offset],
            (char*)data + 79 + offset,
            get_char_offset(
                data[78+offset],
                getint(data, 95+offset),
                getint(data, 99+offset)
            ),
            data[103+offset],
            data[104+offset],
            data[105+offset],
            data[106+offset],
            (char*)data + 107 + offset
        );
    }
}


void free_party() {
    for (int i = 0; i < party->len; i++)
        free(list_get_elem(party, i));

    free_list(party);
}