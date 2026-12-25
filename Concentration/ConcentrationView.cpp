//
// Created by lolmi on 11/24/2024.
//

#include "ConcentrationView.h"
  ConcentrationView::ConcentrationView() {
    if (!font.loadFromFile("OpenSans-Bold.ttf")) {
      throw std::runtime_error("Failed to load font!");
    }
  }

void ConcentrationView::draw(const Grid& grid, sf::RenderWindow& window, int score1, int score2, int currentPlayer) const{
  grid.draw(window);

    // Create score text
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::White);

    // Format the score text
    scoreText.setString(
        "Player 1: " + std::to_string(score1) +
        "  |  Player 2: " + std::to_string(score2) +
        "  |  Current Turn: Player " + std::to_string(currentPlayer)
    );
    scoreText.setPosition(10, 10); // Place the text at the top of the screen

    // Draw the score text
    window.draw(scoreText);

    // If the game is over, display the winner
    if (score1 == 26 || score2 == 26) { // Assuming there are 26 pairs in total
      sf::Text winnerText;
      winnerText.setFont(font);
      winnerText.setCharacterSize(32);
      winnerText.setFillColor(sf::Color::Yellow);
      winnerText.setString(score1 == 26 ? "Player 1 Wins!" : "Player 2 Wins!");
      winnerText.setPosition(250, 300); // Adjust position
      window.draw(winnerText);
    }
}
