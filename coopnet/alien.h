/* One alien for both players (alien.c). */
#pragma once
#include <stdint.h>
#include "proto.h"

int  alien_install(void (*logf)(const char *, ...), int host, int share);   /* hooks; share: the shared alien too. 0 if this build doesn't match */
int  npc_poll(uint32_t (*dead)[2], int max);  /* net thread: NPCs that died here since the last call (script handles) */
void npc_died_there(const uint32_t h[2]);    /* net thread: an NPC died in the partner's game */
void alien_set_host(int host);                /* the role, once the network side knows it */
int  alien_read(AlienExPkt *out);             /* host: our alien as of the last frame (net thread sends it); 1 if found */
void alien_from_host(const AlienExPkt *k);    /* joiner: the host's alien (net thread) */
void alien_partner_at(const float pos[3]);    /* host: where the partner is (net thread), so their running is heard */
int  alien_following(void);                   /* joiner: our alien is following the host's now */
void alien_debug_arm(void);                   /* tests: AIC_DEBUG_SPAWN fires on the next script-thread tick */
void alien_entity_tick(void);                 /* script thread (the call_method hook) */
extern uint32_t (*alien_body_hook)(void);     /* the partner's body in our game (skin.c), 0 if none */
