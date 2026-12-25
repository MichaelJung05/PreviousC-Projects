#include <iostream>
#include "AutoCorrectApp.h"
#include "FileReader.h"
#include "WordSort.h"
#include "Word.h"

int main() {
    // WordSort sorter("C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/file.txt");
    //WordSort sorter("C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/5000-baby-girl-names.txt");

    //AutoCorrectApp app;
    //app.run();
    AutoCorrectApp app2("C:/Users/lolmi/CLionProjects/Auto-Correct-ish(Heapsort)/5000-baby-girl-names.txt");
    app2.run();
    return 0;
}
