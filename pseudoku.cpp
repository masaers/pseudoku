#include "sudoku.hpp"
#include "pseudoku.hpp"
#include <iostream>
#include <functional>
#include <algorithm>


int main(const int argc, const char** argv)
{
  com::masaers::pseudoku::sudoku_board<> board;
  com::masaers::pseudoku::pseudoku_solver<> solve;
  int tried_cells = 0;

  board.read(std::cin, back_inserter(solve.agenda()));
  if (! board.valid()) {
    std::cout << "Provided board not valid." << std::endl;
  }
  solve.clear_agenda(board);
  std::cout << board << std::endl;
  
  if (board.valid() && board.solved()) {
    std::cout << "Found a solution!";
    if (tried_cells > 0) {
      std::cout << " (" << tried_cells
           << " cell" << (tried_cells > 1 ? "s" : "")
           << " had to be solved by trial and error)";
    }
    std::cout << std::endl;
  }
  return board.valid() ? EXIT_SUCCESS : EXIT_FAILURE;
}
