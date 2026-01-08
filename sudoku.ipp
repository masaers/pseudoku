#include <iostream>
#include <cassert>
#include <algorithm>
/******************************************************************************
 * LAYOUT
 ******************************************************************************/

template<int HROWS, int HCOLS>
const std::array<std::array<int, 3*(com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::N-1)>, com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::NN>
com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::dependents_m = com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::create_dependents();

template<int HROWS, int HCOLS>
const std::array<std::array<int, com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::MUTUALLY_EXCLUSIVE_CELLS>, com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::NN>
com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::mutexes_m = com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::create_mutexes();

template<int HROWS, int HCOLS>
const std::array<std::bitset<com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::NN>, com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::NN> com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::mutex_masks_m = com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::create_mutex_masks();


template<int HROWS, int HCOLS>
inline constexpr int com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::pos_of_rowcol(const int row, const int col)
{
  return (row * N) + col;
}

template<int HROWS, int HCOLS>
inline constexpr int com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::pos_of_houseroom(const int house, const int room)
{
  return ((house / HROWS) * HROWS * N) // house row offset
    +    ((house % HROWS) * HCOLS)     // house col offset
    +    ((room / HCOLS) * N)          //  room row offset
    +    (room % HCOLS)                //  room col offset
    ;
}

template<int HROWS, int HCOLS>
inline constexpr int com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::row_of_pos(const int pos)
{
  return pos / N;
}

template<int HROWS, int HCOLS>
inline constexpr int com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::col_of_pos(const int pos)
{
  return pos % N;
}

template<int HROWS, int HCOLS>
inline constexpr int com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::house_of_pos(const int pos)
{
  return ((row_of_pos(pos) / HROWS) * HROWS) + (col_of_pos(pos) / HCOLS);
}

template<int HROWS, int HCOLS>
inline constexpr int com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::room_of_pos(const int pos)
{
  return ((row_of_pos(pos) % HROWS) * HCOLS) + (col_of_pos(pos) % HCOLS);
}

template<int HROWS, int HCOLS>
inline constexpr const int* com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::first_dep(const int pos)
{
  return &dependents_m[pos][0];
}

template<int HROWS, int HCOLS>
inline constexpr const int* com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::last_dep(const int pos)
{
  return &dependents_m[pos][3*(N-1)];
}

template<int HROWS, int HCOLS>
inline constexpr const int* com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::first_row_dep(const int pos)
{
  return first_dep(pos);
}

template<int HROWS, int HCOLS>
inline constexpr const int* com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::first_col_dep(const int pos)
{
  return &dependents_m[pos][N-1];
}

template<int HROWS, int HCOLS>
inline constexpr const int* com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::first_house_dep(const int pos)
{
  return &dependents_m[pos][2*(N-1)];
}

template<int HROWS, int HCOLS>
inline constexpr const int* com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::last_row_dep(const int pos)
{
  return first_col_dep(pos);
}

template<int HROWS, int HCOLS>
inline constexpr const int* com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::last_col_dep(const int pos)
{
  return first_house_dep(pos);
}

template<int HROWS, int HCOLS>
inline constexpr const int* com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::last_house_dep(const int pos)
{
  return last_dep(pos);
}

template<int HROWS, int HCOLS>
inline std::array<std::array<int, 3*(com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::N-1)>, com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::NN>
com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::create_dependents()
{
  std::array<std::array<int, 3*(N-1)>, NN> result;
  for (int pos = 0; pos < NN; ++pos) {
    int dep = 0;
    for (int col = 0; col < N; ++col) {
      if (col != col_of_pos(pos)) {
	result[pos][dep++] = pos_of_rowcol(row_of_pos(pos), col);
      }
    }
    for (int row = 0; row < N; ++row) {
      if (row != row_of_pos(pos)) {
	result[pos][dep++] = pos_of_rowcol(row, col_of_pos(pos));
      }
    }
    for (int room = 0; room < N; ++room) {
      if (room != room_of_pos(pos)) {
	result[pos][dep++] = pos_of_houseroom(house_of_pos(pos), room);
      }
    }
  }
  return result;
}

template<int HROWS, int HCOLS>
inline std::array<std::array<int, com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::MUTUALLY_EXCLUSIVE_CELLS>, com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::NN> com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::create_mutexes()
{
  std::array<std::array<int, MUTUALLY_EXCLUSIVE_CELLS>, NN> result;
  for (int pos = 0; pos < NN; ++pos) {
    int house = house_of_pos(pos);
    int row = row_of_pos(pos);
    int col = col_of_pos(pos);
    int dep = 0;
    for (int room = 0; room < N; ++room) {
      int dpos = pos_of_houseroom(house, room);
      if (pos != dpos) {
	result[pos][dep++] = dpos;
      }
    }
    for (int drow = 0; drow < N; ++drow) {
      if (row != drow) {
	int dpos = pos_of_rowcol(drow, col);
	if (house != house_of_pos(dpos)) {
	  result[pos][dep++] = dpos;
	}
      }
    }
    for (int dcol = 0; dcol < N; ++dcol) {
      if (col != dcol) {
	int dpos = pos_of_rowcol(row, dcol);
	if (house != house_of_pos(dpos)) {
	  result[pos][dep++] = dpos;
	}
      }
    }
    assert(dep == MUTUALLY_EXCLUSIVE_CELLS);
    std::sort(result[pos].begin(), result[pos].end());
  }
  return result;
}

template<int HROWS, int HCOLS>
inline std::array<std::bitset<com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::NN>, com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::NN> com::masaers::pseudoku::sudoku_layout<HROWS, HCOLS>::create_mutex_masks()
{
  std::array<std::bitset<NN>, NN> result;
  for (int pos = 0; pos < NN; ++pos) {
    int house = house_of_pos(pos);
    int row = row_of_pos(pos);
    int col = col_of_pos(pos);
    int dep = 0;
    for (int room = 0; room < N; ++room) {
      result[pos][pos_of_houseroom(house, room)].set();
    }
    for (int drow = 0; drow < N; ++drow) {
      result[pos][pos_of_rowcol(drow, col)].set();
    }
    for (int dcol = 0; dcol < N; ++dcol) {
      result[pos][pos_of_rowcol(row, dcol)].set();
    }
    result[pos][pos].set(false);
  }
  return result;
}


/******************************************************************************
 * BOARD
 ******************************************************************************/

template<typename Layout>
inline bool com::masaers::pseudoku::sudoku_board<Layout>::operator==(const sudoku_board& x) const
{
  bool result = unknown_m == x.unknown_m;
  if (result) {
    for (int i = 0; result && i < Layout::NN; ++i) {
      result = result && cells_m[i] == x.cells_m[i];
    }
  }
  return result;
}

template<typename Layout>
inline bool com::masaers::pseudoku::sudoku_board<Layout>::operator!=(const sudoku_board& x) const
{
  return ! operator==(x);
}

template<typename Layout>
template<typename SolvedIterator>
inline void com::masaers::pseudoku::sudoku_board<Layout>::read(std::istream& is, SolvedIterator&& solved_it)
{
  unknown_m = 0;
  int number;
  for (int pos = 0; pos < Layout::NN; ++pos) {
    is >> number;
    cell_type& cell = (*this)[pos];
    cell.reset();
    if (number == 0) {
      cell = ~cell;
      ++unknown_m;
    } else {
      cell.set(number - 1);
      *solved_it = pos;
      ++solved_it;
    }
  }
}

template<typename Layout>
inline void com::masaers::pseudoku::sudoku_board<Layout>::read(std::istream& is)
{
  unknown_m = 0;
  int number;
  for (int pos = 0; pos < Layout::NN; ++pos) {
    is >> number;
    cell_type& cell = (*this)[pos];
    cell.reset();
    if (number == 0) {
      cell = ~cell;
      ++unknown_m;
    } else {
      cell.set(number - 1);
    }
  }
}

template<typename Layout>
inline void com::masaers::pseudoku::sudoku_board<Layout>::print_to(std::ostream& os) const
{
  for (int i = 0; i < Layout::N; ++i) {
    for (int j = 0; j < Layout::N; ++j) {
      if (j != 0) { os << ' '; }
      const auto& cell = (*this)[Layout::pos_of_rowcol(i, j)];
      for (int k = 0; k < Layout::N; ++k) {
	if (cell[k]) {
	  os << (k + 1);
	} else {
	  os << '.';
	}
      }
    }
    os << std::endl;
  }
}

template<typename Layout>
inline const typename Layout::cell_type com::masaers::pseudoku::sudoku_board<Layout>::get_known_buddies(const int pos)
{
  cell_type result;
  for (auto it = Layout::first_dep(pos); it != Layout::last_dep(pos); ++it) {
    result |= (*this)[*it];
  }
  return result;
}

template<typename Layout>
template<typename OutputIter>
inline bool com::masaers::pseudoku::sudoku_board<Layout>::apply_mask(const int pos, cell_type mask, OutputIter&& out)
{
  cell_type& cell = (*this)[pos];
  mask &= cell;
  if (mask != cell && mask.count() == 1) {
    *out = pos;
    ++out;
    --unknown_m;
  }
  cell = mask;
  return ! cell.none();
}

template<typename Layout>
template<typename OutputIter>
inline void com::masaers::pseudoku::sudoku_board<Layout>::try_mask(const int pos, const cell_type& mask, OutputIter&& out)
{
  cell_type& cell = (*this)[pos];
  if (! solved(cell)) {
    const cell_type new_cell = cell & mask;
    if (solved(new_cell)) {
      cell = new_cell;
      *out = pos;
      ++out;
      --unknown_m;
    }
  }
}

template<typename Layout>
inline std::ranges::subrange<const int*> com::masaers::pseudoku::sudoku_board<Layout>::deps(const int pos) const
{
  return { Layout::first_dep(pos), Layout::last_dep(pos) };
}

template<typename Layout>
inline typename Layout::cell_type com::masaers::pseudoku::sudoku_board<Layout>::make_mask(int value)
{
  cell_type result;
  result.flip(value);
  return result;
}

template<typename Layout>
inline bool com::masaers::pseudoku::sudoku_board<Layout>::solved() const
{
  return unknown_m == 0;
}

template<typename Layout>
inline bool com::masaers::pseudoku::sudoku_board<Layout>::solved(const cell_type& cell) const
{
  return cell.count() == 1;
}

template<typename Layout>
inline bool com::masaers::pseudoku::sudoku_board<Layout>::solved(const int pos) const
{
  return solved((*this)[pos]);
}

template<typename Layout>
inline const int com::masaers::pseudoku::sudoku_board<Layout>::unknown() const
{
  return unknown_m;
}

template<typename Layout>
template<typename OutputIter>
inline bool com::masaers::pseudoku::sudoku_board<Layout>::propagate_solution(const int pos, OutputIter&& out)
{
  bool result = true;
  cell_type mask = ~(*this)[pos];
  for (auto it = Layout::first_dep(pos); result && it != Layout::last_dep(pos); ++it) {
    result = result && apply_mask(*it, mask, out);
  }
  return result;
}

template<typename Layout>
inline typename Layout::cell_type& com::masaers::pseudoku::sudoku_board<Layout>::operator[](const int pos)
{
  return cells_m[pos];
}

template<typename Layout>
inline const typename Layout::cell_type& com::masaers::pseudoku::sudoku_board<Layout>::operator[](const int pos) const
{
  return cells_m[pos];
}

template<typename Layout>
inline bool com::masaers::pseudoku::sudoku_board<Layout>::valid() const
{
  bool result = true;
  for (int i = 0; result && i < Layout::N; ++i) {
    cell_type row{};
    cell_type col{};
    cell_type house{};
    for (int j = 0; result && j < Layout::N; ++j) {
      const auto& row_cell = (*this)[Layout::pos_of_rowcol(i, j)];
      if (row_cell.count() == 1) {
	if ((row & row_cell).any()) {
	  result = false;
	} else {
	  row |= row_cell;
	}
      }
      const auto& col_cell = (*this)[Layout::pos_of_rowcol(j, i)];
      if (col_cell.count() == 1) {
	if ((col & col_cell).any()) {
	  result = false;
	} else {
	  col |= col_cell;
	}
      }
      const auto& room_cell = (*this)[Layout::pos_of_houseroom(i, j)];
      if (room_cell.count() == 1) {
	if ((house & room_cell).any()) {
	  result = false;
	} else {
	  house |= room_cell;
	}
      }
    }
  }
  return result;
}
