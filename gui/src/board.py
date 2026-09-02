import src.engine_bridge as engine

def get_check_square(game):
    check_sq = None
    status = engine.get_position_status(game)

    if status == engine.PositionStatus.POSITION_CHECK or status == engine.PositionStatus.POSITION_CHECKMATE:
        side_to_move = engine.get_side_to_move(game)

        for sq in range(engine.Square.A1, engine.Square.H8 + 1):
            piece = engine.get_piece(game, sq)

            if piece.color == side_to_move and piece.type == engine.PieceType.KING:
                check_sq = sq
                break

    return check_sq