import pygame
import engine_bridge as engine
from display import SQUARE_SIZE

MAX_MOVE_COUNT = 256

def click_square(x, y):
    file = x // SQUARE_SIZE
    rank = 7 - (y // SQUARE_SIZE)

    return engine.Square(rank * 8 + file)


def select_square(game, clicked_square):
    curr_piece = engine.get_piece(game, clicked_square)

    if curr_piece.color == engine.get_side_to_move(game):
        selected_sq = clicked_square
    else:
        selected_sq = None

    return selected_sq


def extract_dests(game, selected_square):
    MoveList = engine.Move * MAX_MOVE_COUNT

    move_list = MoveList()
    move_count = engine.get_legal_moves(game, move_list)

    dest_squares = set()
    capture_squares = set()

    for i in range(0, move_count):
        iter_move = move_list[i]

        if (iter_move.from_sq == selected_square):
            if (iter_move.captured.color != engine.PieceColor.NO_COLOR and iter_move.captured.type != engine.PieceType.NO_TYPE):
                capture_squares.add(engine.Square(iter_move.to_sq))
            else:
                dest_squares.add(engine.Square(iter_move.to_sq))

    return dest_squares, capture_squares