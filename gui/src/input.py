import src.engine as engine
from src.engine import Square, PieceColor, PieceType, MoveFlag, Move
from src.display import SQUARE_SIZE
from src.board import get_orient_file, get_orient_rank, file_of, rank_of, get_sq
from src.state import reset_ui_state

# --------------------------------------------------

MAX_MOVE_COUNT = 256

# --------------------------------------------------

def handle_click(game, click_pos, ui_state):
    if len(ui_state.promo_moves) > 0:
        move = select_promo_move(click_pos, ui_state)
    else:
        clicked_sq = click_square(click_pos, ui_state.orientation)

        piece_moves = get_piece_moves(game, ui_state.selected_sq)
        move = select_move(piece_moves, clicked_sq)

        if move is None:
            reset_ui_state(ui_state)

            ui_state.selected_sq = select_square(game, clicked_sq)
            piece_moves = get_piece_moves(game, ui_state.selected_sq)

            extract_ui(piece_moves, ui_state)
        else:
            if move.flags & MoveFlag.FLAG_PROMOTION:
                extract_promo_moves(piece_moves, clicked_sq, ui_state)
                return None

    return move


def click_square(click_pos, orientation):
    x, y = click_pos

    rank = y // SQUARE_SIZE
    file = x // SQUARE_SIZE

    orient_rank = get_orient_rank(rank, orientation)
    orient_file = get_orient_file(file, orientation)

    return get_sq(orient_file, orient_rank)


def select_square(game, clicked_sq):
    curr_piece = engine.get_piece(game, clicked_sq)

    if curr_piece.color == engine.get_side_to_move(game):
        return clicked_sq
    else:
        return None


def get_piece_moves(game, selected_sq):
    MoveList = Move * MAX_MOVE_COUNT

    move_list = MoveList()
    move_count = engine.get_legal_moves(game, move_list)

    piece_moves = []

    for i in range(0, move_count):
        move = move_list[i]

        if move.from_sq == selected_sq:
            piece_moves.append(move)

    return piece_moves[:move_count]


def extract_ui(piece_moves, ui_state):
    for move in piece_moves:
        if (move.flags & MoveFlag.FLAG_CAPTURE):
            ui_state.capture_sqs.add(Square(move.to_sq))
        else:
            ui_state.quiet_sqs.add(Square(move.to_sq))


def extract_promo_moves(piece_moves, dest_sq, ui_state):
    for move in piece_moves:
        if (move.flags & MoveFlag.FLAG_PROMOTION and move.to_sq == dest_sq):
            ui_state.promo_moves.append(move)


def select_move(piece_moves, dest_sq):
    for move in piece_moves:
        if move.to_sq == dest_sq:
            return move

    return None


def select_promo_move(click_pos, ui_state):
    dest_sq = Square(ui_state.promo_moves[0].to_sq)

    dest_file = file_of(dest_sq)
    dest_rank = rank_of(dest_sq)

    orient_file = get_orient_file(dest_file, ui_state.orientation)
    orient_rank = get_orient_rank(dest_rank, ui_state.orientation)

    dest_x = orient_file * SQUARE_SIZE
    dest_y = orient_rank * SQUARE_SIZE

    if orient_rank == 7:
        dest_y -= 3 * SQUARE_SIZE

    # --------------------------------------------------

    promo_pieces = [
        PieceType.QUEEN,
        PieceType.ROOK,
        PieceType.BISHOP,
        PieceType.KNIGHT
    ]

    # --------------------------------------------------

    x, y = click_pos

    if dest_x <= x < dest_x + SQUARE_SIZE and dest_y <= y < dest_y + 4 * SQUARE_SIZE:
        index = (y - dest_y) // SQUARE_SIZE
        promo_piece = promo_pieces[index]
    else:
        return None

    # --------------------------------------------------
    
    for move in ui_state.promo_moves:
        if move.promotion.type == promo_piece:
            return move

    return None