#ifndef SKINSELECT_H
#define SKINSELECT_H

#include <SFML/Graphics.hpp>
#include "gamelogic.h"

void drawSkinButtons(const GameState& game, sf::RenderWindow& window);
void mouseSkinButtons(GameState& game, const sf::Event::MouseButtonPressed* event);

namespace GameStatuses {
	extern GameStatus themeSelect;
	extern GameStatus pipeSelect;
}

#endif
