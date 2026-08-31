import pygame
import board
import assets

SCREEN_WIDTH  = 800
SCREEN_HEIGHT = 800

pygame.init()

screen = pygame.display.set_mode((SCREEN_WIDTH, SCREEN_HEIGHT))

pieces, squares = assets.load_assets()
pygame.display.set_caption("Chess Engine")
pygame.display.set_icon(pygame.image.load(assets.ICON_DIR/"chess_icon.png"))

clock = pygame.time.Clock()

def main():
    running = True

    while running:
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False

        screen.fill((30, 30, 30))

        board.displayBoard(screen, pieces, squares)

        pygame.display.flip()
        clock.tick(60)

    pygame.quit()


if __name__ == "__main__":
    main()