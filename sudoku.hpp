#pragma once
#include <array>
#include <bitset>
#include <iosfwd>
#include <ranges>

namespace com::masaers::pseudoku {
  // Example:
  // HROWS = 2, HCOLS = 3
  // ... means that  each house (3x3 square  in  classic sudoku) has 2
  // rows and 3 columns. As each house is 2x3, the whole board must be
  // (2x3=) 6 houses  big.  This means that  the board must have 3 x 2
  // houses to get a total of (2x3=) 6 rows and (3x2=) 6 columns.
  //
  // Each cell has a unique identifying position, laid out as follows:
  //
  //  0  1  2 |  3  4  5
  //  6  7  8 |  9 10 11
  // ---------+---------
  // 12 13 14 | 15 16 17
  // 18 19 20 | 21 22 23
  // ---------+---------
  // 24 25 26 | 27 28 29
  // 30 31 32 | 33 34 35
  //
  // The houses are numbered in a similar way:
  //
  //  0       | 1
  //          |
  // ---------+---------
  //  2       | 3
  //          |
  // ---------+---------
  //  4       | 5
  //          |
  //
  // The rows and columns are numbered the computer science way.
  //
  // Furthermore,  the cells in each house  have unique "room" identi-
  // fiers (much like  columns in a row  or rows in a column) that are
  // laid out in row-major order, like so:
  //
  //  0   1   2
  //  3   4   5
  //
  // Every unique position on a board can thus be defined using one of 
  // three ways:
  //
  // 1. its unique identifier,
  // 2. a row-column pair, or
  // 3. a house-room pair.
  //
  // Example:    The cell at position 16 above can be addressed either
  // directly with the unique identifier (16),  with a row-column pair
  // (2, 4), or with a house-room pair (3, 1).
  //
  // Note that the layout of the cells means that columns within a row
  // and rooms within a house are  more efficient to iterate over than
  // rows within a column or the same room over different houses.
  //
  /**
   * The abstract layout of all sudoku boards of a specific size.
   */
  template<int HROWS, int HCOLS = HROWS>
  class sudoku_layout {
  public:
    static constexpr int N = HCOLS * HROWS;
    static constexpr int NN = N * N;
    static constexpr int HOUSES_PER_ROW = HROWS;
    static constexpr int HOUSES_PER_COL = HCOLS;
    static constexpr int MUTUALLY_EXCLUSIVE_CELLS = 3 * N - HCOLS - HROWS - 1;
    typedef std::bitset<N> cell_type;
    /// Gets the absolute position of the Cth column from the Rth row.
    static constexpr int pos_of_rowcol(const int row, const int col);
    // Gets the absolute position of the Rth room in the Hth house.
    static constexpr int pos_of_houseroom(const int house, const int room);
    // Gets the row of the Pth abolute position.
    static constexpr int row_of_pos(const int pos);
    // Gets the column of the Pth absolute position.
    static constexpr int col_of_pos(const int pos);
    // Gets the house of the Pth absolute position.
    static constexpr int house_of_pos(const int pos);
    // Gets the room of the Pth absolute position.
    static constexpr int room_of_pos(const int pos);
    // Returns an iterator to the first dependent of an absolute position.
    static constexpr const int* first_dep(const int pos);
    // Returns an iterator to the last dependent of an absolute position.
    static constexpr const int* last_dep(const int pos);
    // Returns an iterator to the first cell in the same row.
    static constexpr const int* first_row_dep(const int pos);
    // Returns an iterator to the last cell in the same column.
    static constexpr const int* first_col_dep(const int pos);
    // Returns an iterator to the first cell in the same house.
    static constexpr const int* first_house_dep(const int pos);
    // Returns an iterator to the last cell in the same row.
    static constexpr const int* last_row_dep(const int pos);
    // Returns an iterator to the first cell in the same column.
    static constexpr const int* last_col_dep(const int pos);
    // Returns an iterator to the last cell in the same house.
    static constexpr const int* last_house_dep(const int pos);
  protected:
    static std::array<std::array<int, MUTUALLY_EXCLUSIVE_CELLS>, NN> create_mutexes();
    static std::array<std::array<int, 3*(N-1)>, NN> create_dependents();
    static std::array<std::bitset<NN>, NN> create_mutex_masks();
    static const std::array<std::array<int, 3*(N-1)>, NN> dependents_m;
    static const std::array<std::array<int, MUTUALLY_EXCLUSIVE_CELLS>, NN> mutexes_m;
    static const std::array<std::bitset<NN>, NN> mutex_masks_m;
  }; // sudoku_layout


  /**
   * Represents an instance of a sudoku board.
   */
  template<typename Layout = sudoku_layout<3> >
  class sudoku_board {
  public:
    typedef typename Layout::cell_type cell_type;
  protected:
    cell_type cells_m[Layout::NN];
    int unknown_m;
  public:
    static cell_type make_mask(int value);
    bool operator==(const sudoku_board& x) const;
    bool operator!=(const sudoku_board& x) const;
    template<typename OutputIter> void read(std::istream& is, OutputIter&& out);
    void read(std::istream& is);
    void print_to(std::ostream& os) const; 
    const cell_type get_known_buddies(const int pos);
    template<typename OutputIter> bool apply_mask(const int pos, cell_type mask, OutputIter&& out);
    template<typename OutputIter> void try_mask(const int pos, const cell_type& mask, OutputIter&& out);
    std::ranges::subrange<const int*> deps(const int pos) const;
    bool solved() const;
    bool solved(const cell_type& cell) const;
    bool solved(const int pos) const;
    const int unknown() const;
    template<typename OutputIter> bool propagate_solution(const int pos, OutputIter&& out);
    cell_type& operator[](const int pos);
    const cell_type& operator[](const int pos) const;
    bool valid() const;
    friend std::ostream& operator<<(std::ostream& os, const sudoku_board& board) { board.print_to(os); return os; }
  }; // sudoku_board
} // namespace com::masaers

#include "sudoku.ipp"
