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

    //Score text
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(24);
    scoreText.setFillColor(sf::Color::White);

    //Formatting for score text
    scoreText.setString(
        "Player 1: " + std::to_string(score1) +
        "  |  Player 2: " + std::to_string(score2) +
        "  |  Current Turn: Player " + std::to_string(currentPlayer)
    );
    //Placed text at the top of the screen
    scoreText.setPosition(10, 10);

    //Draw the score text only if the game is not over
    if (score1 + score2 < 26) {
      window.draw(scoreText);
    }

    // If the game is over, display the winner
    // All pairs have been matched (52 cards in total, 26 pairs)
    if (score1 + score2 == 26) {
      sf::Text winnerText;
      winnerText.setFont(font);
      winnerText.setCharacterSize(48);
      winnerText.setFillColor(sf::Color::Yellow);

      // Determine winner based on score comparison
      if (score1 > score2) {
        winnerText.setString("Player 1 Wins!");
      } else if (score2 > score1) {
        winnerText.setString("Player 2 Wins!");
      } else {
        winnerText.setString("It's a Tie!");
      }

      // Get the center of the view (world coordinates)
      sf::Vector2f viewCenter = window.getView().getCenter();
      sf::Vector2f viewSize = window.getView().getSize();

      // Center the text in the middle of the view
      winnerText.setPosition(
          viewCenter.x - winnerText.getLocalBounds().width / 2.0f,
          viewCenter.y - winnerText.getLocalBounds().height / 2.0f
      );


      // Draw the winner text
      window.draw(winnerText);
    }
}
