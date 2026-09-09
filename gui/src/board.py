import src.engine as engine
from src.engine import Square, PieceColor, PieceType, PositionStatus

# --------------------------------------------------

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


def is_game_over(pos_status):
    if pos_status in (
        PositionStatus.POSITION_CHECKMATE, 
        PositionStatus.POSITION_STALEMATE, 
        PositionStatus.POSITION_DRAW
    ): 
        return True

    return False


def flip_color(color):
    return PieceColor.BLACK if color == PieceColor.WHITE else PieceColor.WHITE


def get_orient_file(curr_file, orientation):        
    return curr_file if orientation == PieceColor.WHITE else 7 - curr_file


def get_orient_rank(curr_rank, orientation):
    return curr_rank if orientation == PieceColor.BLACK else 7 - curr_rank


def get_sq(file, rank):
    return Square(rank * 8 + file)


def file_of(sq):
    return sq % 8


def rank_of(sq):
    return sq // 8