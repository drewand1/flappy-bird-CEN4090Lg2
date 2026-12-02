#include <SFML/Graphics.hpp>
#include <string>
#include "gamestatuses.h"
#include "gamedraw.h"
#include "gameconfig.h"
#include "background.h"
#include "pipes.h"

constexpr float BOX_W = 180.0f;
constexpr float BOX_H = 90.0f;
constexpr float BOX_GAP = 24.0f;
constexpr float ROW_GAP = 32.0f;
constexpr float GRID_X = (VIEW_WIDTH - (2 * BOX_W + BOX_GAP)) / 2.0f;
constexpr float GRID_Y = 76.0f;

const sf::FloatRect themeButton({VIEW_WIDTH - 208.0f, VIEW_HEIGHT - 85.0f}, {56.0f, 56.0f});
const sf::FloatRect pipeButton({VIEW_WIDTH - 136.0f, VIEW_HEIGHT - 85.0f}, {56.0f, 56.0f});
const sf::FloatRect doneButton({VIEW_WIDTH / 2.0f - 80.0f, 326.0f}, {160.0f, 40.0f});

const sf::FloatRect wholeScene({0.0f, 0.0f}, {VIEW_WIDTH, VIEW_HEIGHT});
const sf::FloatRect pipeScene({250.0f, 100.0f}, {300.0f, 150.0f});

static sf::FloatRect skinSlot(int i) {
	return sf::FloatRect({GRID_X + (i % 2) * (BOX_W + BOX_GAP), GRID_Y + (i / 2) * (BOX_H + ROW_GAP)}, {BOX_W, BOX_H});
}

static void skinLabel(sf::RenderWindow& window, const std::string& words, unsigned int size, sf::Vector2f center) {
	sf::Text label(gameFont, words, size);
	label.setFillColor(sf::Color::White);
	label.setOutlineColor(sf::Color::Black);
	label.setOutlineThickness(2.0f);
	sf::FloatRect bounds = label.getLocalBounds();
	label.setOrigin(bounds.position + bounds.size / 2.0f);
	label.setPosition(center);
	window.draw(label);
}

//shrinks part of the game down into a box on screen, anything outside the box gets cut off
static sf::View porthole(const sf::RenderWindow& window, sf::FloatRect box, sf::FloatRect scene) {
	sf::FloatRect frame = window.getView().getViewport();
	sf::View peek(scene);
	peek.setViewport(sf::FloatRect(
		{frame.position.x + frame.size.x * box.position.x / VIEW_WIDTH, frame.position.y + frame.size.y * box.position.y / VIEW_HEIGHT},
		{frame.size.x * box.size.x / VIEW_WIDTH, frame.size.y * box.size.y / VIEW_HEIGHT}));
	return peek;
}

static void themePeek(sf::RenderWindow& window, int theme, sf::FloatRect box, sf::FloatRect scene, float scroll) {
	sf::View normal = window.getView();
	window.setView(porthole(window, box, scene));
	drawBackground(window, theme, scroll, 0.0f);
	window.setView(normal);
}

static void pipePeek(const GameState& game, sf::RenderWindow& window, int skin, sf::FloatRect box, sf::FloatRect scene) {
	sf::View normal = window.getView();
	window.setView(porthole(window, box, scene));
	drawBackground(window, game.bgTheme, 0.0f, 0.0f);
	drawPipe(window, skin, {VIEW_WIDTH / 2.0f, 165.0f}, false, 165.0f);
	drawPipe(window, skin, {VIEW_WIDTH / 2.0f, 235.0f}, true, VIEW_HEIGHT - 21.0f - 235.0f);

	birdSprite.setTexture(birdSkinTexture(game.birdSkin));
	birdSprite.setRotation(sf::degrees(0));
	birdSprite.setPosition({VIEW_WIDTH / 2.0f - 70.0f, VIEW_HEIGHT / 2.0f});
	window.draw(birdSprite);
	window.setView(normal);
}

static void outline(sf::RenderWindow& window, sf::FloatRect box, sf::Color color, float thickness) {
	sf::RectangleShape edge(box.size);
	edge.setPosition(box.position);
	edge.setFillColor(sf::Color::Transparent);
	edge.setOutlineColor(color);
	edge.setOutlineThickness(thickness);
	window.draw(edge);
}

void drawSkinButtons(const GameState& game, sf::RenderWindow& window) {
	float t = game.clock.getElapsedTime().asSeconds();
	themePeek(window, game.bgTheme, themeButton, {{200.0f, 0.0f}, {400.0f, 400.0f}}, t * 60.0f);
	pipePeek(game, window, game.pipeSkin, pipeButton, {{325.0f, 125.0f}, {150.0f, 150.0f}});

	outline(window, themeButton, sf::Color::White, 2.0f);
	outline(window, pipeButton, sf::Color::White, 2.0f);

	skinLabel(window, "Theme", 10, {themeButton.position.x + themeButton.size.x / 2.0f, themeButton.position.y - 8.0f});
	skinLabel(window, "Pipes", 10, {pipeButton.position.x + pipeButton.size.x / 2.0f, pipeButton.position.y - 8.0f});
}

void mouseSkinButtons(GameState& game, const sf::Event::MouseButtonPressed* event) {
	if (event->button != sf::Mouse::Button::Left) return;

	sf::Vector2f mouse = game.window->mapPixelToCoords(event->position);
	if (themeButton.contains(mouse))
		setGameStatus(game, GameStatuses::themeSelect);
	else if (pipeButton.contains(mouse))
		setGameStatus(game, GameStatuses::pipeSelect);
}

static void drawPicker(const GameState& game, sf::RenderWindow& window, const std::string& heading, bool pipes) {
	drawMenu(game, window);

	sf::RectangleShape shade({VIEW_WIDTH, VIEW_HEIGHT});
	shade.setFillColor(sf::Color(0, 0, 0, 150));
	window.draw(shade);

	sf::RectangleShape panel({528.0f, 368.0f});
	panel.setPosition({(VIEW_WIDTH - 528.0f) / 2.0f, 16.0f});
	panel.setFillColor(sf::Color(0, 0, 0, 150));
	panel.setOutlineColor(sf::Color(255, 255, 255, 90));
	panel.setOutlineThickness(2.0f);
	window.draw(panel);

	skinLabel(window, heading, 24, {VIEW_WIDTH / 2.0f, 48.0f});

	float t = game.clock.getElapsedTime().asSeconds();
	sf::Color gold(255, 215, 0);
	sf::Color grey(200, 200, 200, 160);
	int count = pipes ? PIPE_COUNT : THEME_COUNT;
	for (int i = 0; i < count; i++) {
		sf::FloatRect box = skinSlot(i);
		sf::Vector2f under = {box.position.x + BOX_W / 2.0f, box.position.y + BOX_H + 12.0f};
		if (pipes) {
			pipePeek(game, window, i, box, pipeScene);
			if (i == game.pipeSkin) outline(window, box, gold, 4.0f);
			else outline(window, box, grey, 2.0f);
			skinLabel(window, pipeSkins[i].name, 10, under);
		}
		else {
			themePeek(window, i, box, wholeScene, t * 60.0f);
			if (i == game.bgTheme) outline(window, box, gold, 4.0f);
			else outline(window, box, grey, 2.0f);
			skinLabel(window, themes[i].name, 10, under);
		}
	}

	sf::RectangleShape done(doneButton.size);
	done.setPosition(doneButton.position);
	done.setFillColor(sf::Color(50, 150, 50));
	done.setOutlineColor(sf::Color::White);
	done.setOutlineThickness(2.0f);
	window.draw(done);
	skinLabel(window, "Done", 16, doneButton.position + doneButton.size / 2.0f);
}

static void drawThemeSelect(const GameState& game, sf::RenderWindow& window) {
	drawPicker(game, window, "Choose Your Theme", false);
}

static void drawPipeSelect(const GameState& game, sf::RenderWindow& window) {
	drawPicker(game, window, "Choose Your Pipes", true);
}

static void keyPressedSkinSelect(GameState& game, const sf::Event::KeyPressed* event) {
	if (event->scancode == sf::Keyboard::Scancode::Escape || event->scancode == sf::Keyboard::Scancode::Enter)
		setGameStatus(game, GameStatuses::menu);
}

static void mouseThemeSelect(GameState& game, const sf::Event::MouseButtonPressed* event) {
	if (event->button != sf::Mouse::Button::Left) return;

	sf::Vector2f mouse = game.window->mapPixelToCoords(event->position);
	if (doneButton.contains(mouse)) {
		setGameStatus(game, GameStatuses::menu);
		return;
	}
	for (int i = 0; i < THEME_COUNT; i++)
		if (skinSlot(i).contains(mouse)) game.bgTheme = i;
}

static void mousePipeSelect(GameState& game, const sf::Event::MouseButtonPressed* event) {
	if (event->button != sf::Mouse::Button::Left) return;

	sf::Vector2f mouse = game.window->mapPixelToCoords(event->position);
	if (doneButton.contains(mouse)) {
		setGameStatus(game, GameStatuses::menu);
		return;
	}
	for (int i = 0; i < PIPE_COUNT; i++)
		if (skinSlot(i).contains(mouse)) game.pipeSkin = i;
}

GameStatus GameStatuses::themeSelect = {
	.keyPressed = keyPressedSkinSelect,
	.mouseButtonPressed = mouseThemeSelect,
	.draw = drawThemeSelect
};

GameStatus GameStatuses::pipeSelect = {
	.keyPressed = keyPressedSkinSelect,
	.mouseButtonPressed = mousePipeSelect,
	.draw = drawPipeSelect
};