#include "g_local.h"
#include "ai_bum_sit.h"

static void bum_sit_end_sit (edict_t *self);
static void bum_sit_end_death (edict_t *self);
static void bum_stand_onfire (edict_t *self, float dist);

static mframe_t bum_sit_frames_amb_sit[] =
{
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
};
static mmove_t bum_sit_move_amb_sit = {FRAME_amb_sit_01, FRAME_amb_sit_52, bum_sit_frames_amb_sit, bum_sit_end_sit};

static mframe_t bum_sit_frames_leg_shuf[] =
{
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL},
};
static mmove_t bum_sit_move_leg_shuf = {FRAME_leg_shuf_01, FRAME_leg_shuf_33, bum_sit_frames_leg_shuf, bum_sit_end_sit};

static mframe_t bum_sit_frames_swat_fly[] =
{
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
};
static mmove_t bum_sit_move_swat_fly = {FRAME_swat_fly_01, FRAME_swat_fly_55, bum_sit_frames_swat_fly, bum_sit_end_sit};

static mframe_t bum_sit_frames_swat_fly_onfire[] =
{
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
	{bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL}, {bum_stand_onfire, 0.0f, NULL},
};
static mmove_t bum_sit_move_swat_fly_onfire = {FRAME_swat_fly_01, FRAME_swat_fly_55, bum_sit_frames_swat_fly_onfire, NULL};

static mframe_t bum_sit_frames_cough_l[] =
{
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
};
static mmove_t bum_sit_move_cough_l = {FRAME_cough_l_01, FRAME_cough_l_35, bum_sit_frames_cough_l, bum_sit_end_sit};

static mframe_t bum_sit_frames_pain_r[] =
{
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
};
static mmove_t bum_sit_move_pain_r = {FRAME_pain_r_01, FRAME_pain_r_14, bum_sit_frames_pain_r, bum_sit_end_sit};

static mframe_t bum_sit_frames_pain_l[] =
{
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
};
static mmove_t bum_sit_move_pain_l = {FRAME_pain_l_01, FRAME_pain_l_16, bum_sit_frames_pain_l, bum_sit_end_sit};

static mframe_t bum_sit_frames_death_r[] =
{
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
};
static mmove_t bum_sit_move_death_r = {FRAME_death_r_01, FRAME_death_r_16, bum_sit_frames_death_r, bum_sit_end_death};

static mframe_t bum_sit_frames_death_l[] =
{
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL}, {NULL, 0.0f, NULL},
	{NULL, 0.0f, NULL},
};
static mmove_t bum_sit_move_death_l = {FRAME_death_l_01, FRAME_death_l_17, bum_sit_frames_death_l, bum_sit_end_death};

static void bum_stand_onfire (edict_t *self, float dist)
{
	if (self->onfiretime <= 0)
	{
		self->cast_info.currentmove = self->cast_info.move_stand;
		return;
	}
}

static void bum_sit_end_sit (edict_t *self)
{
	int rnd;

	if (self->cast_info.currentmove == &bum_sit_move_cough_l)
		rnd = rand() % 3;
	else
		rnd = rand() % 5;

	if (rnd < 1)
		self->cast_info.currentmove = &bum_sit_move_amb_sit;
	else if (rnd < 2)
		self->cast_info.currentmove = &bum_sit_move_leg_shuf;
	else if (rnd < 3)
		self->cast_info.currentmove = &bum_sit_move_swat_fly;
	else
		self->cast_info.currentmove = &bum_sit_move_cough_l;
}

static void bum_sit_end_death (edict_t *self)
{
	if (!self->groundentity)
		return;

	self->movetype = MOVETYPE_NONE;
	self->svflags |= SVF_DEADMONSTER;
	if (dm_ragdoll_corpses && dm_ragdoll_corpses->value)
	{
		self->solid = SOLID_NOT;
		self->takedamage = DAMAGE_NO;
	}
	else
	{
		VectorSet (self->mins, -64, -64, -24);
		VectorSet (self->maxs,  64,  64, -4);
	}
	gi.linkentity (self);
}

static void bum_sit_pain (edict_t *self, edict_t *other, float kick, int damage, int mdx_part, int mdx_subobject)
{
	if (level.time < self->pain_debounce_time)
		return;

	self->pain_debounce_time = level.time + 3 + random();

	gi.sound (self, CHAN_VOICE, gi.soundindex ("actors/bum/pain.wav"), 1, 3, 0);

	if (rand() % 100 > 50)
		self->cast_info.currentmove = &bum_sit_move_pain_r;
	else
		self->cast_info.currentmove = &bum_sit_move_pain_l;
}

static void bum_sit_die (edict_t *self, edict_t *inflictor, edict_t *attacker, int damage, vec3_t point, int mdx_part, int mdx_subobject)
{
	self->takedamage = DAMAGE_YES;

	if (DeathByGib (self, inflictor, attacker, damage))
	{
		self->deadflag = DEAD_DEAD;
		GibEntity (self, inflictor, damage);
		return;
	}

	if (self->deadflag == DEAD_DEAD)
		return;

	self->deadflag = DEAD_DEAD;

	gi.sound (self, CHAN_VOICE, gi.soundindex ("actors/bum/death.wav"), 1, 3, 0);

	if (rand() % 100 > 50)
		self->cast_info.currentmove = &bum_sit_move_death_r;
	else
		self->cast_info.currentmove = &bum_sit_move_death_l;
}

static void bum_avoid (edict_t *self, edict_t *other, qboolean face)
{
	self->cast_info.currentmove = &bum_sit_move_swat_fly;
}

static void bum_catch_on_fire (edict_t *self, edict_t *other)
{
	self->enemy = NULL;
	self->cast_info.currentmove = &bum_sit_move_swat_fly_onfire;
}

/*QUAKED cast_bum_sit (1 .5 0) (-24 -24 -24) (24 24 48) x TRIGGERED_START x x x
cast_group 0 neutral
model="models\actors\bum_sit\"
*/
void SP_cast_bum_sit (edict_t *self)
{
	int		i;
	char	*head_skin, *body_skin, *legs_skin;
	int		skin;
	size_t	art_len = 0;

	if (deathmatch_value && dm_cast_bum && !dm_cast_bum->value && !(sv_allow_dm_entities && sv_allow_dm_entities->value))
	{
		G_FreeEdict (self);
		return;
	}

	self->movetype = MOVETYPE_STEP;
	self->solid = SOLID_BBOX;
	VectorSet (self->mins, -24, -24, -24);
	VectorSet (self->maxs,  24,  24,  48);

	self->s.skinnum = (self->skin - 1) * 3;

	if (!self->art_skins)
	{
		self->art_skins = gi.TagMalloc (12, TAG_LEVEL);
		strcpy (self->art_skins, "001 001 001");
	}

	if (self->art_skins)
	{
		art_len = strlen (self->art_skins);
		for (i = 0; i < 11 && (size_t)i < art_len; i++)
			if (self->art_skins[i] == ' ')
				self->art_skins[i] = '\0';

		head_skin = &self->art_skins[0];
		body_skin = (art_len > 4) ? &self->art_skins[4] : head_skin;
		legs_skin = (art_len > 8) ? &self->art_skins[8] : body_skin;
	}
	else
	{
		head_skin = body_skin = legs_skin = NULL;
	}

	memset (&(self->s.model_parts[0]), 0, sizeof(model_part_t) * MAX_MODEL_PARTS);

	self->s.num_parts++;
	self->s.model_parts[PART_HEAD].modelindex = gi.modelindex ("models/actors/bum_sit/head.mdx");
	if (head_skin)
		skin = gi.skinindex (self->s.model_parts[PART_HEAD].modelindex, head_skin);
	else
		skin = self->s.skinnum;
	for (i = 0; i < MAX_MODELPART_OBJECTS; i++)
		self->s.model_parts[PART_HEAD].baseskin = self->s.model_parts[PART_HEAD].skinnum[i] = skin;
	gi.GetObjectBounds ("models/actors/bum_sit/head.mdx", &self->s.model_parts[PART_HEAD]);

	self->s.num_parts++;
	self->s.model_parts[PART_LEGS].modelindex = gi.modelindex ("models/actors/bum_sit/legs.mdx");
	if (legs_skin)
		skin = gi.skinindex (self->s.model_parts[PART_LEGS].modelindex, legs_skin);
	else
		skin = self->s.skinnum;
	for (i = 0; i < MAX_MODELPART_OBJECTS; i++)
		self->s.model_parts[PART_LEGS].baseskin = self->s.model_parts[PART_LEGS].skinnum[i] = skin;
	gi.GetObjectBounds ("models/actors/bum_sit/legs.mdx", &self->s.model_parts[PART_LEGS]);

	self->s.num_parts++;
	self->s.model_parts[PART_BODY].modelindex = gi.modelindex ("models/actors/bum_sit/body.mdx");
	if (body_skin)
		skin = gi.skinindex (self->s.model_parts[PART_BODY].modelindex, body_skin);
	else
		skin = self->s.skinnum;
	for (i = 0; i < MAX_MODELPART_OBJECTS; i++)
		self->s.model_parts[PART_BODY].baseskin = self->s.model_parts[PART_BODY].skinnum[i] = skin;
	gi.GetObjectBounds ("models/actors/bum_sit/body.mdx", &self->s.model_parts[PART_BODY]);

	if (self->count & 1)
	{
		self->s.num_parts++;
		self->s.model_parts[PART_CIGAR].modelindex = gi.modelindex ("models/actors/bum_sit/cigar.mdx");
		for (i = 0; i < MAX_MODELPART_OBJECTS; i++)
			self->s.model_parts[PART_CIGAR].baseskin = self->s.model_parts[PART_CIGAR].skinnum[i] = 0;
		gi.GetObjectBounds ("models/actors/runt/cigar.mdx", &self->s.model_parts[PART_CIGAR]);
	}

	if (self->count & 2)
	{
		self->s.num_parts++;
		self->s.model_parts[PART_HAT].modelindex = gi.modelindex ("models/actors/bum_sit/fedora.mdx");
		for (i = 0; i < MAX_MODELPART_OBJECTS; i++)
			self->s.model_parts[PART_HAT].baseskin = self->s.model_parts[PART_HAT].skinnum[i] = 0;
		gi.GetObjectBounds ("models/actors/bum_sit/fedora.mdx", &self->s.model_parts[PART_HAT]);
	}
	else if (self->count & 4)
	{
		self->s.num_parts++;
		self->s.model_parts[PART_HAT].modelindex = gi.modelindex ("models/actors/bum_sit/stetson.mdx");
		for (i = 0; i < MAX_MODELPART_OBJECTS; i++)
			self->s.model_parts[PART_HAT].baseskin = self->s.model_parts[PART_HAT].skinnum[i] = 0;
		gi.GetObjectBounds ("models/actors/bum_sit/stetson.mdx", &self->s.model_parts[PART_HAT]);
	}
	else if (self->count & 8)
	{
		self->s.num_parts++;
		self->s.model_parts[PART_HAT].modelindex = gi.modelindex ("models/actors/bum_sit/cap.mdx");
		for (i = 0; i < MAX_MODELPART_OBJECTS; i++)
			self->s.model_parts[PART_HAT].baseskin = self->s.model_parts[PART_HAT].skinnum[i] = 0;
		gi.GetObjectBounds ("models/actors/bum_sit/cap.mdx", &self->s.model_parts[PART_HAT]);
	}

	if (self->art_skins)
	{
		if (art_len > 3)
			self->art_skins[3] = ' ';
		if (art_len > 7)
			self->art_skins[7] = ' ';
	}

	if (!self->health)
		self->health = 100;

	self->gib_health = -200;
	self->mass = 200;
	self->gender = GENDER_MALE;

	self->pain = bum_sit_pain;
	self->die = bum_sit_die;

	self->cast_info.checkattack = NULL;
	self->cast_info.attack = NULL;
	self->cast_info.long_attack = NULL;
	self->cast_info.talk = bum_sit_end_sit;
	self->cast_info.avoid = bum_avoid;
	self->cast_info.backoff = NULL;
	self->cast_info.catch_fire = bum_catch_on_fire;
	self->cast_info.max_attack_distance = 64;

	self->cast_info.move_stand = &bum_sit_move_amb_sit;
	self->cast_info.move_crstand = NULL;
	self->cast_info.move_run = NULL;
	self->cast_info.move_runwalk = NULL;
	self->cast_info.move_crwalk = NULL;
	self->cast_info.move_jump = NULL;
	self->cast_info.move_avoid_walk = NULL;
	self->cast_info.move_avoid_run = NULL;
	self->cast_info.move_avoid_reverse_walk = NULL;
	self->cast_info.move_avoid_reverse_run = NULL;
	self->cast_info.move_avoid_crwalk = NULL;
	self->cast_info.move_crouch_down = NULL;
	self->cast_info.move_stand_up = NULL;
	self->cast_info.move_lside_step = NULL;
	self->cast_info.move_rside_step = NULL;
	self->cast_info.move_start_climb = NULL;
	self->cast_info.move_end_climb = NULL;
	self->cast_info.move_evade = NULL;
	self->cast_info.move_stand_evade = NULL;

	gi.linkentity (self);

	self->cast_info.currentmove = self->cast_info.move_stand;

	if (!self->cast_info.scale)
		self->cast_info.scale = MODEL_SCALE;

	self->s.scale = self->cast_info.scale - 1.0f;
	self->cast_info.aiflags |= (AI_TALK | AI_NOWALK_FACE);

	walking_cast_start (self);
}
