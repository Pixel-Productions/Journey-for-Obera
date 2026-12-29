#include "../falltree/engine.h"
#include "constants.h"
#include "character.h"
#include "assets.h"
#include "save.h"
#include "spell.h"
#include "battle.h"

#pragma once

void show_flavor(char *speech) {
    in_dialogue = true;
    can_move = false;

    txt->transform.pos.x = 16;

    txtbox->visible = true;

    memset(dialogue, 0, 88);

    for (int i = 0; i < strlen(speech); i++) {
        dialogue[i] = speech[i];

        puts("Dialogue character printed! Char: ");
        putc(speech[i], stdout);
        putc('\n', stdout);
        
        yield();
    }

    while (jfo->mouse.button != 0)
        yield();

    txtbox->visible = false;

    can_move = true;
}

void show_dialogue(image portrait, int sprite, char *speech) {
    in_dialogue = true;
    can_move = false;

    txt->transform.pos.x = 64;

    txtbox->visible = true;

    animated_sprite_set_image(speaker, portrait);
    animated_sprite_set_frame(speaker, sprite);

    speaker->visible = true;

    memset(dialogue, 0, 88);

    for (int i = 0; i < strlen(speech); i++) {
        dialogue[i] = speech[i];

        yield();
    }

    while (jfo->mouse.button != 0)
        yield();

    txtbox->visible = false;
    speaker->visible = false;

    can_move = true;
}


static void show_intro_flavor(object obj, char *speech) {
    memset(obj->type.text->string, 0, 88);

    for (int i = 0; i < strlen(speech); i++) {
        obj->type.text->string[i] = speech[i];
        
        yield();
    }
}

void intro() {
    overlay->visible = true;
    overlay->type.rect->color = 0xFF;

    char csnmsg[110] = "";
    object csntxt = object_init(jfo, TEXT, fnt_default_white, csnmsg, 22);
    csntxt->transform.pos.x = 52;
    csntxt->transform.pos.y = 60;
    csntxt->zidx = 2;
    scene_add_object(mainscn, csntxt);

    show_intro_flavor(csntxt, "In the land of Obera,\nthere are three\nkingdoms...");
    sleep(3);
    show_intro_flavor(csntxt, "Moridia, the Magic\nPeople, Avia, the\nWinged People, and\nHume, the Mundane\nPeople.");
    sleep(3);
    show_intro_flavor(csntxt, "For 1000 years,\npeace has been kept\nbetween the\nnations...");
    sleep(3);
    show_intro_flavor(csntxt, "But the new Human\nLord Volnahm has\nbroken that peace.");
    sleep(3);
    show_intro_flavor(csntxt, "Desiring power only\nfor himself, he\nsends his forces to\ninvade the\nneighboring nations.");
    sleep(3);
    show_intro_flavor(csntxt, "Your Moridian\nvillage has not been\nattacked, but it is\nonly a matter of\ntime...");
    sleep(3);
    
    scene_remove_object(mainscn, csntxt);
    object_queue_free(jfo, csntxt);

    shoura->transform.pos.x = 156;
    shoura->transform.pos.y = 56;

    show_dialogue(img_portrait_mother, 1, "Shoura! Wake up!");
    can_move = false;

    for (int i = 255; i > 0; i--) {
        overlay->type.rect->color = i;
        usleep(33333);
    }
    overlay->visible = false;

    sleep(1);
    show_dialogue(img_portrait_mother, 1, "Quickly! The ceremony has almost begun!");

    animated_sprite_set_frame(shoura, 4);
    for (int i = 0; i < 24; i++) {
        shoura->transform.pos.x -= 1;
        usleep(33333);
    }
    animated_sprite_set_frame(shoura, 0);

    can_move = true;
    seen_intro = true;
}

void mother_greet(void *obj) {
    object mother = (object)obj;

    mother->vel.y = 1;
    move_steps(mother, 16);

    mother->vel.y = 0;
    mother->vel.x = 1;
    move_steps(mother, 32);

    sleep(1);
    show_dialogue(img_portrait_mother, 0, "There you are! Hurry on outside, you're just in time!");

    mother->vel.y = -1;
    mother->vel.x = 0;
    move_steps(mother, 32);

    animated_sprite_set_frame(mother, 0);
    seen_mother_greet = true;
}

void marrin_greet(void *) {
    animated_sprite_set_frame(shoura, 8);

    party_add_member(1, "Marrin", marrin, 20, 20, false, 0, NULL);

    marrin->vel.y = NORMALIZE(shoura->transform.pos.y - marrin->transform.pos.y);
    move_steps(marrin, abs((shoura->transform.pos.y - 8) - marrin->transform.pos.y));

    marrin->vel.y = 0;
    marrin->vel.x = NORMALIZE(shoura->transform.pos.x - marrin->transform.pos.x);
    move_steps(marrin, abs(shoura->transform.pos.x - marrin->transform.pos.x));

    animated_sprite_set_frame(marrin, 0);

    sleep(1);
    show_dialogue(img_portrait_marrin, 0, "Oh, Shoura.");
    show_dialogue(img_portrait_shoura, 0, "Marrin! Are you excited for the ceremony?");
    show_dialogue(img_portrait_marrin, 0, "The ceremony? Ah, yes, I suppose.");
    show_dialogue(img_portrait_marrin, 0, "Lead the way, then.");

    marrin->vel.y = 0;
    marrin->vel.x = -1;
    move_steps(marrin, 16);
    marrin->vel.x = 0;
    marrin->vel.y = 1;
    move_steps(marrin, 32);
    marrin->vel.y = 0;
    marrin->vel.x = 1;
    move_steps(marrin, 16);

    animated_sprite_set_frame(marrin, 8);
    seen_marrin_greet = true;
}

void mysterious_wind(void *) {
    shoura->transform.pos = (vec2) {
        .x = 144,
        .y = 124
    };
    marrin->transform.pos = (vec2) {
        .x = 160,
        .y = 124
    };

    show_flavor("You gained Magic! Press E to open your spellbook.");
    show_flavor("In your spellbook, you will see two categories: EV and BO.");
    show_flavor("EV spells can be used 'everywhere', but BO spells can be used in 'battle only'.");

    member m_shoura = (member)list_get_elem(party, 0);
    member m_marrin = (member)list_get_elem(party, 1);

    member_add_spell(m_shoura, 0);
    member_add_spell(m_marrin, 1);

    m_shoura->magic = true;
    m_marrin->magic = true;

    sleep(1);
    animated_sprite_set_frame(marrin, 0);
    sleep(1);

    show_dialogue(img_portrait_marrin, 1, "Well, now what should we do?");
    show_dialogue(img_portrait_shoura, 0, "I know! Let's go to the forest to try out our new ability!");
    animated_sprite_set_frame(marrin, 4);
    show_dialogue(img_portrait_marrin, 5, "Oh, that's a great idea! Let's go!");

    seen_ceremony = true;
}


void bruce_encounter(void *obj) {
    object bruce = (object)obj;

    sleep(1);

    animated_sprite_set_frame(bruce, 4);

    sleep(1);

    show_dialogue(img_portrait_bruce, 0, "Hey!");
    show_dialogue(img_portrait_bruce, 0, "What are you two PUNKS doing here?");
    show_dialogue(img_portrait_marrin, 2, "*sigh* Hello, Bruce...");
    show_dialogue(img_portrait_bruce, 0, "Hello to you too! PUNK!!");
    show_dialogue(img_portrait_bruce, 1, "Anyways, this is my area! Don't come any further, ya hear?");
    show_dialogue(img_portrait_marrin, 3, "But... the forest is this way.");
    show_dialogue(img_portrait_bruce, 2, "Well, TOO BAD!! If you wanna get through, you're gonna have to get through me!");
    show_dialogue(img_portrait_marrin, 4, "*sigh* Let's just get this over with...");

    start_battle(1, BRUCE);
}