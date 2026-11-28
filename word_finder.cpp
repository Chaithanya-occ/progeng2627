#include <iostream>
#include <string>
#include <vector>

struct Match {
    bool found = false;
    int row = 0;
    int col = 0;
    bool horizontal = true;  
};

std::vector<std::string> blank_sol(const std::vector<std::string>& grid) {
    std::vector<std::string> blank;
    for(int i=0 ; i < grid.size(); i++){
        std::string k = grid[i];
        std::string row = "";
        for(int j =0 ; j < k.size(); j++){
            row = row + "#";
        }
        blank.push_back(row);
    }
    return blank;
}

bool matches_h(const std::vector<std::string>& grid, const std::string& word,
                        int r, int c) {
    
    for (int i = 0; i < word.size(); i++) {
        if (grid[r][c + i] != word[i]) return false;
    }
    return true;
}

bool matches_v(const std::vector<std::string>& grid, const std::string& word,
                      int r, int c) {
    
    for (std::size_t i = 0; i < word.size(); i++) {
        if (grid[r + i][c] != word[i]) return false;
    }
    return true;
}

Match search_word(const std::vector<std::string>& grid, const std::string& word) {
    Match result;
    for (int r = 0; r < grid.size(); r++) {
        for (int c = 0; c < grid[r].size() ; c++) {
            if (matches_h(grid, word, r, c)) {
                result.found = true;
                result.row = r;
                result.col = c;
                result.horizontal = true;
                return result;
            }
            if (matches_v(grid, word, r, c)) {
                result.found = true;
                result.row = r;
                result.col = c;
                result.horizontal = false;
                return result;
            }
        }
    }
    return result;
}

void mark_h(std::vector<std::string>& solution, const std::string& word,
                     int r, int c) {
    for (int i = 0; i < word.size(); i++) {
        solution[r][c + i] = word[i];
    }
}

void mark_v(std::vector<std::string>& solution, const std::string& word,
                   int r, int c) {
    for (int i = 0; i < word.size(); i++) {
        solution[r + i][c] = word[i];
    }
}

void find_words(const std::vector<std::string>& grid,const std::vector<std::string>& words,
std::vector<std::string>& solution,std::vector<std::string>& not_found) {

    solution = blank_sol(grid);

    for (int i = 0; i < words.size(); i++) {
    const std::string& word = words[i];

        Match m = search_word(grid, word);
        if (!m.found) {
            not_found.push_back(word);
        } else if (m.horizontal) {
            mark_h(solution, word, m.row, m.col);
        } else {
            mark_v(solution, word, m.row, m.col);
        }
    }
    
}

int main(){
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
    } else {
        std::cout << "test failed" << std::endl;
    }

    std::cout << "solution:" << std::endl;
    for (std::size_t i = 0; i < solution.size(); i++) {
        std::cout << solution[i] << std::endl;
    }

    std::cout << "not found:" << std::endl;
    for (std::size_t i = 0; i < not_found.size(); i++) {
        std::cout << not_found[i] << std::endl;
    }
}