//
// Created by lolmi on 10/22/2024.
//

#include "Collision.h"
bool Collision::hasCollided(const sf::FloatRect &obj1, const sf::FloatRect &obj2){
  return obj1.intersects(obj2);
}