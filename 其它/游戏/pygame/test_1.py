import pygame as pg


try:
    pg.init()
    screen = pg.display.set_mode((400, 400))
    pg.display.set_caption("键盘控制示例")

    player_pos = [200, 200]
    player_size = 50
    speed = 5

    clock = pg.time.Clock()
    running = True

    while running:
        for event in pg.event.get():
            if event.type == pg.QUIT:
                running = False

        # 获取所有按下的键
        keys = pg.key.get_pressed()
        
        # 根据按键更新位置
        if keys[pg.K_LEFT]:
            player_pos[0] -= speed
        if keys[pg.K_RIGHT]:
            player_pos[0] += speed
        if keys[pg.K_UP]:
            player_pos[1] -= speed
        if keys[pg.K_DOWN]:
            player_pos[1] += speed

        # 边界检查
        player_pos[0] = max(0, min(player_pos[0], 400 - player_size))
        player_pos[1] = max(0, min(player_pos[1], 400 - player_size))

        screen.fill((0, 0, 0))
        
        # 绘制玩家
        pg.draw.rect(screen, (0, 255, 0), (*player_pos, player_size, player_size))

        pg.display.flip()
        clock.tick(60)
finally:
    pg.quit()
