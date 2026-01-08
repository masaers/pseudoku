#pragma once
#include "sudoku.hpp"
#include <algorithm>
#include <vector>

namespace com::masaers::pseudoku {

  template<typename Layout>
  class trivial_solver {
  public:
    sudoku_board<Layout> operator()(sudoku_board<Layout> board);
  protected:
    void analyze_board(const sudoku_board<Layout>& board);
    bool propagate_solutions(sudoku_board<Layout>& board);
    bool apply_mask(sudoku_board<Layout>& board, int pos, const typename sudoku_board<Layout>::cell_type& mask);
  private:
    std::deque<int> agenda_m;
    std::deque<int>& agenda();
  }; // trivial_solver


  template<typename Layout>
  class depth_first_solver : trivial_solver<Layout> {
  public:
    const sudoku_board<Layout>& operator()(const sudoku_board<Layout>& board);
    const std::vector<sudoku_board<Layout> >& operator()(const sudoku_board<Layout>& board, std::size_t solutions);
  protected:
    void depth_first(const sudoku_board<Layout>& board, std::size_t solutions);
  private:
    std::vector<sudoku_board<Layout> > solutions_m;
  }; // depth_first_solver

} // namespace com::masaers::pseudoku

#include "solver.ipp"
