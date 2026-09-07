import ctypes
import os

from pathlib import Path
from enum import IntEnum

# Paths ---------------------------------------------

PROJECT_ROOT = Path(__file__).resolve().parent.parent.parent

DLL_PATH = (
    PROJECT_ROOT / "bin" / "debug" / "chess_engine.dll"
)

MSYS_DLL_DIR = Path(r"C:\msys64\ucrt64\bin")


# Load DLL ------------------------------------------

os.add_dll_directory(str(MSYS_DLL_DIR))
engine = ctypes.CDLL(str(DLL_PATH))


# Public engine enums -------------------------------

class Square(IntEnum):
    A1 = 0
    B1 = 1
    C1 = 2
    D1 = 3
    E1 = 4
    F1 = 5
    G1 = 6
    H1 = 7

    A2 = 8
    B2 = 9
    C2 = 10
    D2 = 11
    E2 = 12
    F2 = 13
    G2 = 14
    H2 = 15

    A3 = 16
    B3 = 17
    C3 = 18
    D3 = 19
    E3 = 20
    F3 = 21
    G3 = 22
    H3 = 23

    A4 = 24
    B4 = 25
    C4 = 26
    D4 = 27
    E4 = 28
    F4 = 29
    G4 = 30
    H4 = 31

    A5 = 32
    B5 = 33
    C5 = 34
    D5 = 35
    E5 = 36
    F5 = 37
    G5 = 38
    H5 = 39

    A6 = 40
    B6 = 41
    C6 = 42
    D6 = 43
    E6 = 44
    F6 = 45
    G6 = 46
    H6 = 47

    A7 = 48
    B7 = 49
    C7 = 50
    D7 = 51
    E7 = 52
    F7 = 53
    G7 = 54
    H7 = 55

    A8 = 56
    B8 = 57
    C8 = 58
    D8 = 59
    E8 = 60
    F8 = 61
    G8 = 62
    H8 = 63

    NO_SQUARE = 64


class PieceColor(IntEnum):
    WHITE    = 0
    BLACK    = 1
    BOTH     = 2
    NO_COLOR = 3


class PieceType(IntEnum):
    PAWN    = 0
    KNIGHT  = 1
    BISHOP  = 2 
    ROOK    = 3 
    QUEEN   = 4 
    KING    = 5 
    NO_TYPE = 6


class PositionStatus(IntEnum):
    POSITION_NORMAL    = 0
    POSITION_CHECK     = 1
    POSITION_CHECKMATE = 2
    POSITION_STALEMATE = 3
    POSITION_DRAW      = 4


class DrawReason(IntEnum):
    DRAW_INSUFFICIENT_MATERIAL = 0
    DRAW_FIFTY_MOVE            = 1
    DRAW_SEVENTY_FIVE_MOVE     = 2
    DRAW_THREEFOLD_REPETITION  = 3
    DRAW_FIVEFOLD_REPETITION   = 4
    DRAW_NONE                  = 5


class MoveFlag(IntEnum):
    NO_FLAG          = 0,
    FLAG_CAPTURE     = 1 << 0
    FLAG_PROMOTION   = 1 << 1
    FLAG_EN_PASSANT  = 1 << 2
    FLAG_CASTLE      = 1 << 3
    FLAG_DOUBLE_PUSH = 1 << 4


class GameMode(IntEnum):
    GAME_MODE_PVP  = 0
    GAME_MODE_PVE  = 1
    GAME_MODE_EVE  = 2
    GAME_MODE_NONE = 3


class PlayerType(IntEnum):
    PLAYER_HUMAN   = 0
    PLAYER_ENGINE  = 1
    NO_PLAYER_TYPE = 2


# Public C types ------------------------------------

class Piece(ctypes.Structure):
    _fields_ = [
        ("color", ctypes.c_int),
        ("type" , ctypes.c_int)
    ]


class Move(ctypes.Structure):
    _fields_ = [
        ("piece"    , Piece),
        ("from_sq"  , ctypes.c_int),
        ("to_sq"    , ctypes.c_int),
        ("captured" , Piece),
        ("promotion", Piece),
        ("flags"    , ctypes.c_uint8),
    ]


# API signatures ------------------------------------

# Start/End
engine.engineInit.argtypes = [ctypes.c_size_t]
engine.engineInit.restype  = None

engine.engineShutdown.argtypes = []
engine.engineShutdown.restype  = None


# Game lifetime
engine.engineCreateGame.argtypes = []
engine.engineCreateGame.restype  = ctypes.c_void_p

engine.engineDestroyGame.argtypes = [ctypes.c_void_p]
engine.engineDestroyGame.restype  = None


# Game
engine.engineNewGame.argtypes = [ctypes.c_void_p]
engine.engineNewGame.restype  = None

engine.engineLoadFEN.argtypes = [ctypes.c_void_p, ctypes.c_char_p]
engine.engineLoadFEN.restype  = ctypes.c_bool

engine.engineGetPiece.argtypes = [ctypes.c_void_p, ctypes.c_int]
engine.engineGetPiece.restype  = Piece

engine.engineGetSideToMove.argtypes = [ctypes.c_void_p]
engine.engineGetSideToMove.restype  = ctypes.c_int

engine.engineMakeMove.argtypes = [ctypes.c_void_p, Move]
engine.engineMakeMove.restype  = ctypes.c_bool

engine.engineUnmakeMove.argtypes = [ctypes.c_void_p]
engine.engineUnmakeMove.restype  = ctypes.c_bool

engine.engineGetLegalMoves.argtypes = [ctypes.c_void_p, ctypes.POINTER(Move)]
engine.engineGetLegalMoves.restype  = ctypes.c_int

engine.engineSearchBestMove.argtypes = [
    ctypes.c_void_p, 
    ctypes.c_int, 
    ctypes.c_uint64, 
    ctypes.POINTER(Move)
]
engine.engineSearchBestMove.restype  = ctypes.c_bool

engine.engineGetPositionStatus.argtypes = [ctypes.c_void_p]
engine.engineGetPositionStatus.restype  = ctypes.c_int

engine.engineGetDrawReason.argtypes = [ctypes.c_void_p]
engine.engineGetDrawReason.restype  = ctypes.c_int


# Game configuration
engine.engineCreateGameConfig.argtypes = []
engine.engineCreateGameConfig.restype  = ctypes.c_void_p

engine.engineConfigureGameConfig.argtypes = [
    ctypes.c_void_p,
    ctypes.c_int,
    ctypes.c_int,
    ctypes.c_int,
    ctypes.c_int,
]
engine.engineConfigureGameConfig.restype = None

engine.engineGetGameMode.argtypes = [ctypes.c_void_p]
engine.engineGetGameMode.restype  = ctypes.c_int

engine.engineGetPlayerType.argtypes = [ctypes.c_void_p, ctypes.c_int]
engine.engineGetPlayerType.restype  = ctypes.c_int

engine.engineGetPlayerDepth.argtypes = [ctypes.c_void_p, ctypes.c_int]
engine.engineGetPlayerDepth.restype  = ctypes.c_int


# Python API ----------------------------------------

#Start/End
def init_engine(mb):
    engine.engineInit(mb)


def shutdown_engine():
    engine.engineShutdown()


# Game lifetime
def create_game():
    return engine.engineCreateGame()


def destroy_game(game):
    engine.engineDestroyGame(game)


# Game
def new_game(game):
    engine.engineNewGame(game)


def load_fen(game, fen):
    return engine.engineLoadFEN(game, fen.encode("utf-8"))


def get_piece(game, sq):
    return engine.engineGetPiece(game, sq);


def get_side_to_move(game):
    return PieceColor(engine.engineGetSideToMove(game))


def make_move(game, move):
    return engine.engineMakeMove(game, move)


def unmake_move(game):
    return engine.engineUnmakeMove(game)


def get_legal_moves(game, move_list):
    return engine.engineGetLegalMoves(game, move_list)


def search_best_move(game, depth, time_limit):
    move = Move()

    engine.engineSearchBestMove(
        game, 
        depth, 
        time_limit, 
        ctypes.byref(move)
    );

    return move


def get_position_status(game):
    return PositionStatus(engine.engineGetPositionStatus(game))


def get_draw_reason(game):
    return DrawReason(engine.engineGetDrawReason(game))


# Game configuration
def create_game_config():
    return engine.engineCreateGameConfig()


def configure_game_config(game_config, game_mode, human_side, depth_1, depth_2):
    engine.engineConfigureGameConfig(game_config, game_mode, human_side, depth_1, depth_2)


def get_game_mode(game_config):
    return GameMode(engine.engineGetGameMode(game_config))


def get_player_type(game_config, side):
    return PlayerType(engine.engineGetPlayerType(game_config, side))


def get_player_depth(game_config, side):
    return engine.engineGetPlayerDepth(game_config, side)