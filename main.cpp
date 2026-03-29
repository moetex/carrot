
#include <iostream>
#include <print>
#include <sstream>
#include <string>
#include <vector>

constexpr size_t SQUARE_COUNT = 64;

enum class Player { WHITE, BLACK };


enum class PieceType {
    NONE,
    W_PAWN,
    W_ROOK,
    W_BISHOP,
    W_KNIGHT,
    W_KING,
    W_QUEEN,
    B_PAWN,
    B_ROOK,
    B_BISHOP,
    B_KNIGHT,
    B_KING,
    B_QUEEN,
};

namespace Castling_Rights {
    constexpr uint8_t NONE = 0;
    constexpr uint8_t WK = 1 << 0;
    constexpr uint8_t WQ = 1 << 1;
    constexpr uint8_t BK = 1 << 2;
    constexpr uint8_t BQ = 1 << 3;
    constexpr uint8_t ALL = WK | WQ | BK | BQ;
}; // namespace Castling_Rights


struct BoardState final {

    Player player;
    std::array<PieceType, SQUARE_COUNT> squares;
    int enpassant_square;

    uint8_t castling_rights;

    int half_moving_count;
    int full_moving_count;
};


/**
 *  2^6 = 64 (from squares) 
 *  2^6 = 64 (to squares)
 *  2^4 = 16 (flags) 
 *  [4-bits FLAGS]  [6-bits TO]  [6-bits FROM]
 */
auto move(int from, int to, int flags) -> uint16_t {
    return from | (to << 6) | (flags << 12);
}


auto char_to_piece(char c) -> PieceType {
    switch (c) {
        case 'P':
            return PieceType::W_PAWN;
        case 'R':
            return PieceType::W_ROOK;
        case 'B':
            return PieceType::W_BISHOP;
        case 'N':
            return PieceType::W_KNIGHT;
        case 'K':
            return PieceType::W_KING;
        case 'Q':
            return PieceType::W_QUEEN;
        case 'p':
            return PieceType::B_PAWN;
        case 'r':
            return PieceType::B_ROOK;
        case 'b':
            return PieceType::B_BISHOP;
        case 'n':
            return PieceType::B_KNIGHT;
        case 'k':
            return PieceType::B_KING;
        case 'q':
            return PieceType::B_QUEEN;
        default:
            throw std::runtime_error("Invalid piece character");
    }
}

auto piece_to_char(PieceType piece) -> char {
    switch (piece) {
        case PieceType::W_PAWN:
            return 'P';
        case PieceType::W_ROOK:
            return 'R';
        case PieceType::W_BISHOP:
            return 'B';
        case PieceType::W_KNIGHT:
            return 'N';
        case PieceType::W_KING:
            return 'K';
        case PieceType::W_QUEEN:
            return 'Q';
        case PieceType::B_PAWN:
            return 'p';
        case PieceType::B_ROOK:
            return 'r';
        case PieceType::B_BISHOP:
            return 'b';
        case PieceType::B_KNIGHT:
            return 'n';
        case PieceType::B_KING:
            return 'k';
        case PieceType::B_QUEEN:
            return 'q';
        case PieceType::NONE:
            return '.';
        default:
            return '?';
    }
}

auto populate_board(BoardState& state, std::string const& fen) -> void {

    auto chunks = std::vector<std::string>{};
    auto segment = std::string{};
    auto ss = std::stringstream(fen);
    while (std::getline(ss, segment, ' ')) {
        chunks.push_back(segment);
    }

    // board
    auto board = chunks[0];

    auto current_rank = 7;
    auto current_file = 0;

    for (auto character : board) {
        auto index = (current_rank * 8) + current_file;

        if (character == '/') {
            current_rank--;
            current_file = 0;
        } else if (std::isalpha(character)) {
            state.squares.at(index) = char_to_piece(character);
            current_file++;
        } else {
            current_file += character - '0';
        }
    }

    // active player
    state.player = chunks[1] == "w" ? Player::WHITE : Player::BLACK;

    // castling rights
    auto castling_string = chunks[2];
    if (castling_string == "-") {
        state.castling_rights = Castling_Rights::NONE;
    } else if (castling_string.size() == 4) {
        state.castling_rights = Castling_Rights::ALL;
    } else {
        state.castling_rights = Castling_Rights::NONE;
        for (auto c : castling_string) {
            if (c == 'K')
                state.castling_rights |= Castling_Rights::WK;
            if (c == 'Q')
                state.castling_rights |= Castling_Rights::WQ;
            if (c == 'k')
                state.castling_rights |= Castling_Rights::BK;
            if (c == 'q')
                state.castling_rights |= Castling_Rights::BQ;
        }
    }

    // en passant
    if (chunks[3] == "-") {
        state.enpassant_square = -1;
    } else {
        auto file = chunks[3].at(0) - 'a';
        auto rank = chunks[3].at(1) - '1';
        state.enpassant_square = (rank * 8) + file;
    }

    // half and full move
    state.half_moving_count = std::stoi(chunks[4]);
    state.full_moving_count = std::stoi(chunks[5]);
}

auto print_board(BoardState& board) -> void {
    std::println("\n");
    std::println("  +--------------------------+");
    for (auto rank{ 7 }; rank >= 0; rank--) {
        std::print("{} |  ", rank + 1);
        for (auto file{ 0 }; file < 8; file++) {
            std::print("{}  ", piece_to_char(board.squares.at((rank * 8) + file)));
        }
        std::println("|");
    }
    std::println("  +--------------------------+");
    std::println("     a  b  c  d  e  f  g  h\n");
}

auto main() -> int {
    auto board_state = BoardState{};
    board_state.castling_rights = Castling_Rights::NONE;

    populate_board(board_state, "5/8/8/4p1K1/2k1P3/8/8/8 b - - 0 1");
    print_board(board_state);
}
