#include <iostream>
#include <vector>
#include <string>

void find_words(
    const std::vector<std::string>& grid,
    const std::vector<std::string>& words,
    std::vector<std::string>& solution,
    std::vector<std::string>& not_found
)
{
    
    solution.clear();
    not_found.clear();
    for (int i = 0; i < grid.size(); i++) {
        solution.push_back(std::string(grid[i].size(), '#')); 
    }

    for (int w = 0; w < words.size(); w++) {
        std::string word = words[w];
        bool found = false;

        for (int r = 0; r < grid.size() && !found; r++) {
            for (int c = 0; c < grid[r].size() && !found; c++) {

  
                if (c + word.size() <= grid[r].size()) {
                    bool match = true;
                    for (int k = 0; k < word.size(); k++) {
                        if (grid[r][c + k] != word[k]) {
                            match = false;
                            break;
                        }
                    }
                    if (match) {
                        for (int k = 0; k < word.size(); k++) {
                            solution[r][c + k] = word[k];
                        }
                        found = true;
                    }
                }

              
                if (!found && r + word.size() <= grid.size()) {
                    bool match = true;
                    for (int k = 0; k < word.size(); k++) {
                        if (c >= grid[r + k].size() || grid[r + k][c] != word[k]) {
                            match = false;
                            break;
                        }
                    }
                    if (match) {
                        for (int k = 0; k < word.size(); k++) {
                            solution[r + k][c] = word[k];
                        }
                        found = true;
                    }
                }
            }
        }

        if (!found) {
            not_found.push_back(word);
        }
    }
}

int main() {

    std::vector<std::string> grid = {
        "xappleg",
        "dzeazkg",
        "zwazzbx",
        "dxnqzoy",
        "qyueytp",
        "pythtyg"
    };

    std::vector<std::string> words = {"peanut", "bot", "mango", "apple", "cinnamon"};
    std::vector<std::string> solution;
    std::vector<std::string> not_found;

    find_words(grid, words, solution, not_found);

    std::vector<std::string> expected_solution = {
        "#apple#",
        "##e####",
        "##a##b#",
        "##n##o#",
        "##u##t#",
        "##t####"
    };

    std::vector<std::string> expected_not_found = {"mango", "cinnamon"};

    if ((solution == expected_solution) && (not_found == expected_not_found)) {
        std::cout << "test passed" << std::endl;
    }
    else {
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for (int i = 0; i < solution.size(); i++) {
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for (int i = 0; i < not_found.size(); i++) {
        std::cout << not_found[i] << std::endl;
    }
}