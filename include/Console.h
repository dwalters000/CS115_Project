#ifndef CONSOLE_H
#define CONSOLE_H

#include <string>
#include "Game.h"

//parses one command line and applies it to the game; returns a message for the player
//commands: select <name>, select <row> <col>, target <row> <col>, step (or an empty line)
std::string handleCommand(Game& game, const std::string& line);

//draws the map with each character's symbol in its cell, one row per line
std::string renderGame(const Game& game);

#endif