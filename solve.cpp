#include "sudoku.hpp"
#include "pseudoku.hpp"
#include "solver.hpp"
#include "timer.hpp"
#include <iostream>
#include <fstream>
#include <functional>
#include <algorithm>

template<typename Layout>
bool process_board(com::masaers::pseudoku::sudoku_board<Layout>& board, com::masaers::timer& solve_time, const std::size_t max_solutions)
{
  static com::masaers::pseudoku::trivial_solver<Layout> trivial;
  static com::masaers::pseudoku::depth_first_solver<Layout> depth_first;
  bool result = false;
  com::masaers::timer local_time;
  if (board.valid()) {
    std::cout << board << std::endl;
    local_time.start();
    board = trivial(board);
    local_time.stop();
    if (board.valid() && board.solved()) {
      std::cout << board << std::endl;
      std::cout << "Found trivial solution!" << std::endl;
      result = true;
    } else {
      std::cout << "Looking for at most " << max_solutions << " solution(s)..." << std::endl;
      local_time.start();
      auto boards = depth_first(board, max_solutions);
      local_time.stop();
      if (boards.empty()) {
	std::cout << "Failed to find solution." << std::endl;
      } else {
	std::cout << boards.front() << std::endl;
	std::cout << "Found " << boards.size() << " solution(s)!" << std::endl;
        result = true;
      }
    }
  } else {
    std::cout << "Provided board not valid." << std::endl;
  }
  std::cout << "Time spent solving this problem: " << local_time << "." << std::endl;
  solve_time += local_time;
  return result;
}


int main(const int argc, const char** argv)
{
  com::masaers::timer solve_time;
  com::masaers::timer program_time;
  program_time.start();
  bool exit_status = true;
  std::size_t max_solutions = 1;

  com::masaers::pseudoku::sudoku_board<> board;

  if (argc > 1) {
    for (int i = 1; i < argc; ++i) {
      std::ifstream file(argv[i]);
      board.read(file);
      std::cout << "file: " << argv[i] << std::endl;
      exit_status = exit_status && process_board(board, solve_time, max_solutions);
    }
  } else {
    board.read(std::cin);
    exit_status = exit_status && process_board(board, solve_time, max_solutions);
  }

  std::cout << "Time spent solving: " << solve_time << "." << std::endl;
  program_time.stop();
  std::cout << "Total runtime: " << program_time << std::endl;

  return exit_status ? EXIT_SUCCESS : EXIT_FAILURE;
}
