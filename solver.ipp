#include <ranges>

template<typename Layout>
inline com::masaers::pseudoku::sudoku_board<Layout> com::masaers::pseudoku::trivial_solver<Layout>::operator()(sudoku_board<Layout> board)
{
  analyze_board(board);
  propagate_solutions(board);
  return board;
}

template<typename Layout>
inline std::deque<int>& com::masaers::pseudoku::trivial_solver<Layout>::agenda()
{
  return agenda_m;
}

template<typename Layout>
inline void com::masaers::pseudoku::trivial_solver<Layout>::analyze_board(const sudoku_board<Layout>& board)
{
  agenda_m.clear();
  for (int pos = 0; pos < Layout::NN; ++pos) {
    if (board.solved(pos)) {
      agenda_m.emplace_back(pos);
    }
  }
}

template<typename Layout>
inline bool com::masaers::pseudoku::trivial_solver<Layout>::propagate_solutions(sudoku_board<Layout>& board)
{
  bool result = true;
  while (!agenda_m.empty()) {
    const auto mask = ~board[agenda_m.front()];
    for (const auto& dep : board.deps(agenda_m.front())) {
      result = result && board.apply_mask(dep, mask, std::back_inserter(agenda_m));
    }
    agenda_m.pop_front();
  }
  return result;
}

template<typename Layout>
inline bool com::masaers::pseudoku::trivial_solver<Layout>::apply_mask(sudoku_board<Layout>& board, int pos, const typename sudoku_board<Layout>::cell_type& mask)
{
  return board.apply_mask(pos, mask, back_inserter(agenda_m))
    &&   propagate_solutions(board);
}

template<typename Layout>
inline const com::masaers::pseudoku::sudoku_board<Layout>& com::masaers::pseudoku::depth_first_solver<Layout>::operator()(const sudoku_board<Layout>& board)
{
  solutions_m.clear();
  depth_first(board, 1);
  if (solutions_m.empty()) {
    return board;
  } else {
    return solutions_m.front();
  }
}

template<typename Layout>
inline const std::vector<com::masaers::pseudoku::sudoku_board<Layout> >& com::masaers::pseudoku::depth_first_solver<Layout>::operator()(const sudoku_board<Layout>& board, std::size_t solutions)
{
  solutions_m.clear();
  depth_first(board, solutions);
  return solutions_m;
}

template<typename Layout>
void com::masaers::pseudoku::depth_first_solver<Layout>::depth_first(const sudoku_board<Layout>& board, std::size_t solutions)
{
  std::vector<sudoku_board<Layout> > frontier{{ board }};
  while (! frontier.empty() && solutions_m.size() < solutions) {
    if (frontier.back().solved()) {
      solutions_m.emplace_back(frontier.back());
      frontier.pop_back();
    } else {
      sudoku_board<Layout> b = frontier.back();
      frontier.pop_back();
      for (int pos = 0; pos < Layout::NN; ++pos) {
        if (! b.solved(pos)) {
          for (int value = 0; value < Layout::N; ++value) {
            if (b[pos][value]) {
              frontier.emplace_back(b);
              if (! this->apply_mask(frontier.back(), pos, sudoku_board<Layout>::make_mask(value))) {
                frontier.pop_back();
              }
            }
          }
          break;
        }
      }
    }
  }
}
