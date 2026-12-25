//
// Created by lolmi on 5/12/2025.
//

#include "SlidingPuzzleApp.h"
#include "Malena/Utilities/TextureSlicer.h"
SlidingPuzzleApp::SlidingPuzzleApp()
: Application(sf::VideoMode({720, 420}, 32), "Sliding Puzzle App", *this), dimension(3), numSwaps(5) {}

SlidingPuzzleApp::SlidingPuzzleApp(int dimension, int numSwaps)
: Application(sf::VideoMode({720, 420}, 32), "Sliding Puzzle App", *this), dimension(dimension), numSwaps(numSwaps) {}

void SlidingPuzzleApp::initialization() {
    texture.loadFromFile("C:/Users/lolmi/CLionProjects/SlidingPuzzle/CelineDog.png");
    sf::Vector2u windowDimensions = ml::WindowManager::getWindow().getSize();
    float ratioForSpacing = 0.01f;
    float usedWidth = windowDimensions.x * 0.95f;
    float usedHeigth = windowDimensions.y * 0.95f;
    float maxWidthOfBox = usedWidth / 3;
    float maxHeightOfBox = usedHeigth / 3;
    boxDimension = std::min(maxWidthOfBox, maxHeightOfBox);
    spacing = boxDimension * ratioForSpacing;

    for (int i = 0; i < dimension; i++) {
        std::vector<ml::Rectangle> spriteHorizontal;
        for (int j = 0; j < dimension; j++) {
            spriteHorizontal.push_back(ml::Rectangle());
        }
        spriteRects.push_back(spriteHorizontal);
    }

    //intialize solver object based on dimension member var
    SlidingPuzzleSolver solver(dimension);
    //Generate board with numSwaps swaps
    solver.generateBoard(numSwaps);
    //solve the puzzle, solving the board generates the path. I will have a vector of the history of the board states
    //that led to the solution
    solver.aStar(solver.getBoard());
    //get the path
    path = solver.getPath();
    //draw/animate using the vector of strings
    //get the number of steps explored
    int numStatesExplored = solver.getNumberOfStepsExplored();
    for(int i = 0; i < path.size(); i++) {
        std::cout << "Step "<< i << " " << path[i] << std::endl;
    }
    std::cout << std::endl;
    std::cout << "Number of states explored: " << numStatesExplored << "\n";
    std::cout << "Size of path: " << path.size() << "\n";
    //iterate through the spriteRects to print 3x3 puzzle board
    std::string board  = solver.getBoard();
    // std::cout << solver.getBoard() << " ";
    //Splices sprite sheet png based on dimension
    ml::ImageRects rects = ml::TextureSlicer::getImageRects(texture, dimension, dimension);

    /*
     *I chose to draw the board using a 2D vector of ml::Rectangle and placing ml::ImageRect on top of them.
     * I am using characters '1' through '8' and '_' in my board string. Subtracting '0' from the character gives me the int value of
     * it. The sprite sheet is however 0-indexed. This means that '1' represents tile 0 and etc. and so I would have to convert
     * '1' to 0. I did this by first subtracting '0' from the char to convert it to a int and then subtracting 1 to convert the number
     * to the zero index of the sprite sheet.
     * This means that for example in the string _13456782, tile '1' is tile 0 and would be have imageRect [0][1].
     */
    for(int i = 0; i < board.size(); i++) {
        int row = i / dimension;
        int col = i % dimension;
        // std::cout << "Sprite Rect row : " << row << " Col: " << col << std::endl;
        ml::Rectangle& spriteRect = spriteRects[row][col];
        if(board[i] == '_') {
            spriteRect.setTexture(nullptr);
            spriteRect.setFillColor(sf::Color::Black);
            spriteRect.setSize({boxDimension, boxDimension});
            spriteRect.setPosition({col * (boxDimension + spacing) + spacing, row * (boxDimension + spacing) + spacing});
            addComponent(spriteRect);
        }
        else {
            //the spriteRect should correspond to the number in index i of the string - 1
            int spriteNumber = board[i] - '1';
            // std::cout << "Sprite number at index i : " << spriteNumber << std::endl;
            int spriteRow = (spriteNumber/ 3);
            int spriteCol = (spriteNumber % 3);
            // std::cout << "Sprite row : " << spriteRow << " Sprite Col: " << spriteCol << std::endl << std::endl;
            sf::IntRect intRect = rects.getIntRect(spriteRow, spriteCol);
            spriteRect.setSize({boxDimension, boxDimension});
            spriteRect.setTextureRect(intRect);
            spriteRect.setTexture(&texture);
            spriteRect.setPosition({col * (boxDimension + spacing) + spacing, row * (boxDimension + spacing) + spacing});
            addComponent(spriteRect);
        }
    }
}

void SlidingPuzzleApp::registerEvents() {
        //onKeypress polls twice?
        spriteRects[0][0].onKeypress([this](){
            // std::cout << "value of i: " << i << " " << path[i] << '\n';
             if(i < path.size()) {
                std::cout << "value of i: " << i << " " << path[i] << '\n';
                std::string curBoard = path[i];
                animateBoard(curBoard);
                i++;
                if(i >= path.size()) {
                    i = 0;
                    std::cout << "value of i reset: " << path[i] << "\n";
                }
            }
    });
}

//overlays intrect on top of the ml::Rectangle. This approch is inefficent because it reassigns the intrect for each rectangle
//in the 2d vector of rectangles. Maybe try changing the intrect of the rectangle that was changed, otherwise leave the rest alone.
void SlidingPuzzleApp::animateBoard(std::string board) {
    ml::ImageRects rects = ml::TextureSlicer::getImageRects(texture, dimension, dimension);
    for(int i = 0; i < board.size(); i++) {
        int row = i / dimension;
        int col = i % dimension;
        ml::Rectangle& spriteRect = spriteRects[row][col];
        if(board[i] == '_') {
            spriteRect.setTexture(nullptr);
            spriteRect.setFillColor(sf::Color::Black);
            // spriteRect.setSize({boxDimension, boxDimension});
            // spriteRect.setPosition({col * (boxDimension + spacing) + spacing, row * (boxDimension + spacing) + spacing});
        }
        else {
            //the spriteRect should correspond to the number in index i of the string - 1
            int spriteNumber = board[i] - '1';
            int spriteRow = (spriteNumber/ 3);
            int spriteCol = (spriteNumber % 3);
            sf::IntRect intRect = rects.getIntRect(spriteRow, spriteCol);
            //I found out that I was setting the fill color of the empty tile to black with no texture which meant that I had to clear the
            //fill color to allow the texture to be displayed since the fill color is layered on top of the texture
            spriteRect.setFillColor(sf::Color::White);
            spriteRect.setTextureRect(intRect);
            spriteRect.setTexture(&texture);
        }
    }
}
