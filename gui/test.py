from engine_bridge import (
    init_engine,
    shutdown_engine,
    create_game,
    destroy_game,
    new_game,
    get_piece,
    Square,
    PieceColor,
    PieceType,
)


def print_piece(square):
    piece = get_piece(game, square)

    color = PieceColor(piece.color)
    piece_type = PieceType(piece.type)

    print(
        f"{square.name}: "
        f"{color.name} {piece_type.name}"
    )


# ---------------------------------------------------
# Engine setup
# ---------------------------------------------------

init_engine(16)

game = create_game()

new_game(game)


# ---------------------------------------------------
# Test known squares
# ---------------------------------------------------

print_piece(Square.A1)
print_piece(Square.E1)
print_piece(Square.A2)
print_piece(Square.A3)
print_piece(Square.A7)
print_piece(Square.A8)
print_piece(Square.E8)


# ---------------------------------------------------
# Cleanup
# ---------------------------------------------------

destroy_game(game)

shutdown_engine()