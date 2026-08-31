from assets import load_assets

SQUARE_SIZE = 100
BOARD_SIZE = SQUARE_SIZE * 8

def displayBoard(screen, pieces, squares):
    for rank in range(0, 8):
        for file in range(0, 8):
            sq_color = "dark" if (rank + file) % 2 == 0 else "light"

            x = file * SQUARE_SIZE
            y = (7 - rank) * SQUARE_SIZE

            if rank == 0 and file == 0:
                sq_variant = "a1"
            elif rank == 0:
                sq_variant = chr(ord("a") + file)
            elif file == 0:
                sq_variant = str(rank + 1)
            else:
                sq_variant = "default"
                
            sq_state = "normal"
            
            screen.blit(squares[sq_color][sq_state][sq_variant], (x, y))