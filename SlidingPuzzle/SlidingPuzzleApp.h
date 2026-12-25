//
// Created by lolmi on 5/12/2025.
//

#ifndef SLIDINGPUZZLEAPP_H
#define SLIDINGPUZZLEAPP_H
#include <Malena/common.hpp>
#include "Malena/Utilities/TextureSlicer.h"
#include "SlidingPuzzleSolver.h"

class SlidingPuzzleApp : public ml::Application{
    private:
        sf::Texture texture;
        float spacing, boxDimension;
        std::vector<std::vector<ml::Rectangle>> spriteRects;
        int dimension, numSwaps;
        std::vector<std::string> path;
        int i = 1;
    public:
        //default is 3x3
        SlidingPuzzleApp();
        SlidingPuzzleApp(int dimension, int numSwaps);

        void initialization() override;
        void registerEvents() override;
        //function to overlay intrect on rectangle objects
        void animateBoard(std::string board);
        void animateBoard(std::vector<std::string> boards);

};
#endif //SLIDINGPUZZLEAPP_H
