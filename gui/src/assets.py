import pygame
from pathlib import Path
from src.state import Assets
from src.engine import PieceColor, PieceType

# --------------------------------------------------

GUI_DIR = Path(__file__).resolve().parent.parent
SPRITES_DIR = GUI_DIR / "sprites"

ICON_DIR    = SPRITES_DIR / "icon"
LABEL_DIR   = SPRITES_DIR / "labels"
OVERLAY_DIR = SPRITES_DIR / "overlays"
PIECE_DIR   = SPRITES_DIR / "pieces"
PROMO_DIR   = SPRITES_DIR / "promo"
RESULT_DIR  = SPRITES_DIR / "results"
SQUARE_DIR  = SPRITES_DIR / "squares"

# --------------------------------------------------

def load_assets():
    piece_assets = {
        PieceColor.BLACK: {
            PieceType.PAWN  : pygame.image.load(PIECE_DIR / "piece_bp.png").convert_alpha(),
            PieceType.KNIGHT: pygame.image.load(PIECE_DIR / "piece_bn.png").convert_alpha(),
            PieceType.BISHOP: pygame.image.load(PIECE_DIR / "piece_bb.png").convert_alpha(),
            PieceType.ROOK  : pygame.image.load(PIECE_DIR / "piece_br.png").convert_alpha(),
            PieceType.QUEEN : pygame.image.load(PIECE_DIR / "piece_bq.png").convert_alpha(),
            PieceType.KING  : pygame.image.load(PIECE_DIR / "piece_bk.png").convert_alpha(),
        },

        PieceColor.WHITE: {
            PieceType.PAWN  : pygame.image.load(PIECE_DIR / "piece_wp.png").convert_alpha(),
            PieceType.KNIGHT: pygame.image.load(PIECE_DIR / "piece_wn.png").convert_alpha(),
            PieceType.BISHOP: pygame.image.load(PIECE_DIR / "piece_wb.png").convert_alpha(),
            PieceType.ROOK  : pygame.image.load(PIECE_DIR / "piece_wr.png").convert_alpha(),
            PieceType.QUEEN : pygame.image.load(PIECE_DIR / "piece_wq.png").convert_alpha(),
            PieceType.KING  : pygame.image.load(PIECE_DIR / "piece_wk.png").convert_alpha(),
        }
    }

    # --------------------------------------------------

    square_assets = {
        "dark": {
            "active": pygame.image.load(SQUARE_DIR / "active_dark.png").convert_alpha(),
            "check" : pygame.image.load(SQUARE_DIR / "check_dark.png").convert_alpha(),
            "normal": pygame.image.load(SQUARE_DIR / "normal_dark.png").convert_alpha(),
            "prev"  : pygame.image.load(SQUARE_DIR / "prev_dark.png").convert_alpha()
        },

        "light": {
            "active": pygame.image.load(SQUARE_DIR / "active_light.png").convert_alpha(),
            "check" : pygame.image.load(SQUARE_DIR / "check_light.png").convert_alpha(),
            "normal": pygame.image.load(SQUARE_DIR / "normal_light.png").convert_alpha(),
            "prev"  : pygame.image.load(SQUARE_DIR / "prev_light.png").convert_alpha()
        }
    }

    # --------------------------------------------------

    label_assets = {
        "dark": {
            "1": pygame.image.load(LABEL_DIR / "dark_1.png").convert_alpha(),
            "2": pygame.image.load(LABEL_DIR / "dark_2.png").convert_alpha(),
            "3": pygame.image.load(LABEL_DIR / "dark_3.png").convert_alpha(),
            "4": pygame.image.load(LABEL_DIR / "dark_4.png").convert_alpha(),
            "5": pygame.image.load(LABEL_DIR / "dark_5.png").convert_alpha(),
            "6": pygame.image.load(LABEL_DIR / "dark_6.png").convert_alpha(),
            "7": pygame.image.load(LABEL_DIR / "dark_7.png").convert_alpha(),
            "8": pygame.image.load(LABEL_DIR / "dark_8.png").convert_alpha(),

            "a": pygame.image.load(LABEL_DIR / "dark_a.png").convert_alpha(),
            "b": pygame.image.load(LABEL_DIR / "dark_b.png").convert_alpha(),
            "c": pygame.image.load(LABEL_DIR / "dark_c.png").convert_alpha(),
            "d": pygame.image.load(LABEL_DIR / "dark_d.png").convert_alpha(),
            "e": pygame.image.load(LABEL_DIR / "dark_e.png").convert_alpha(),
            "f": pygame.image.load(LABEL_DIR / "dark_f.png").convert_alpha(),
            "g": pygame.image.load(LABEL_DIR / "dark_g.png").convert_alpha(),
            "h": pygame.image.load(LABEL_DIR / "dark_h.png").convert_alpha()
        },

        "light": {
            "1": pygame.image.load(LABEL_DIR / "light_1.png").convert_alpha(),
            "2": pygame.image.load(LABEL_DIR / "light_2.png").convert_alpha(),
            "3": pygame.image.load(LABEL_DIR / "light_3.png").convert_alpha(),
            "4": pygame.image.load(LABEL_DIR / "light_4.png").convert_alpha(),
            "5": pygame.image.load(LABEL_DIR / "light_5.png").convert_alpha(),
            "6": pygame.image.load(LABEL_DIR / "light_6.png").convert_alpha(),
            "7": pygame.image.load(LABEL_DIR / "light_7.png").convert_alpha(),
            "8": pygame.image.load(LABEL_DIR / "light_8.png").convert_alpha(),

            "a": pygame.image.load(LABEL_DIR / "light_a.png").convert_alpha(),
            "b": pygame.image.load(LABEL_DIR / "light_b.png").convert_alpha(),
            "c": pygame.image.load(LABEL_DIR / "light_c.png").convert_alpha(),
            "d": pygame.image.load(LABEL_DIR / "light_d.png").convert_alpha(),
            "e": pygame.image.load(LABEL_DIR / "light_e.png").convert_alpha(),
            "f": pygame.image.load(LABEL_DIR / "light_f.png").convert_alpha(),
            "g": pygame.image.load(LABEL_DIR / "light_g.png").convert_alpha(),
            "h": pygame.image.load(LABEL_DIR / "light_h.png").convert_alpha()
        }
    }

    # --------------------------------------------------

    overlay_assets = {
        "capture": pygame.image.load(OVERLAY_DIR / "capture_hint.png").convert_alpha(),
        "move"   : pygame.image.load(OVERLAY_DIR / "move_hint.png").convert_alpha()
    }

    # --------------------------------------------------

    result_assets = {
        "winner": pygame.image.load(RESULT_DIR / "result_winner.png").convert_alpha(),
        "loser" : pygame.image.load(RESULT_DIR / "result_loser.png").convert_alpha(),
        "draw"  : pygame.image.load(RESULT_DIR / "result_draw.png").convert_alpha()
    }

    # --------------------------------------------------

    promo_assets = {
        "dark": {
            PieceColor.BLACK: pygame.image.load(PROMO_DIR / "black_dark.png").convert_alpha(),
            PieceColor.WHITE: pygame.image.load(PROMO_DIR / "white_dark.png").convert_alpha()
        },

        "light": {
            PieceColor.BLACK: pygame.image.load(PROMO_DIR / "black_light.png").convert_alpha(),
            PieceColor.WHITE: pygame.image.load(PROMO_DIR / "white_light.png").convert_alpha()
        }
    }

    # --------------------------------------------------

    return Assets(
        pieces   = piece_assets,
        squares  = square_assets,
        labels   = label_assets,
        overlays = overlay_assets,
        results  = result_assets,
        promo    = promo_assets
    )