import src.engine as engine
from src.engine import Square, PieceType, PositionStatus

def get_check_sq(game):
    check_sq = None
    status = engine.get_position_status(game)

    if status == PositionStatus.POSITION_CHECK:
        side_to_move = engine.get_side_to_move(game)

        for sq in range(Square.A1, Square.H8 + 1):
            piece = engine.get_piece(game, sq)

            if piece.color == side_to_move and piece.type == PieceType.KING:
                check_sq = sq
                break

    return check_sq


def is_game_over(position_status):
    if position_status in (
        PositionStatus.POSITION_CHECKMATE, 
        PositionStatus.POSITION_STALEMATE, 
        PositionStatus.POSITION_DRAW
    ): 
        return True

    return False