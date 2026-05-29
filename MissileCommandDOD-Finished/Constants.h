#pragma once

const int DISPLAY_WIDTH = 240;
const int DISPLAY_HEIGHT = 160;
const int DISPLAY_SCALE = 4;

const float GROUND_LEVEL = 20.0f;

const int CITY_COUNT = 6;
const int BASE_COUNT = 3;
const int TARGET_COUNT = CITY_COUNT + BASE_COUNT;

const int MAX_MISSILES = 128;
const int MAX_EXPLOSIONS = 64;

const int BASE_MAX_AMMO = 10;

const float PLAYER_MISSILE_SPEED = 65.0f;

const float ENEMY_START_SPEED = 10.0f;
const float ENEMY_SPEED_INCREASE = 0.35f;

const float ENEMY_START_SPAWN_TIME = 3.0f;
const float ENEMY_MIN_SPAWN_TIME = 0.35f;
const float ENEMY_SPAWN_DECREASE = 0.04f;

const float BASE_RELOAD_TIME = 1.0f;

const float EXPLOSION_GROW_SPEED = 80.0f;
const float EXPLOSION_MAX_RADIUS = 16.0f;

const int EXPLOSION_DAMAGE = 100;