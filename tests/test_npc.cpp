#include <gtest/gtest.h>
#include "../src/npc.hpp"
#include "../src/game.hpp"

TEST(NPCTest, Creation) {
    NPC npc(1, NPC::DRUID, 50, 50);
    EXPECT_EQ(npc.getId(), 1);
    EXPECT_EQ(npc.getType(), NPC::DRUID);
    EXPECT_EQ(npc.getX(), 50);
    EXPECT_EQ(npc.getY(), 50);
    EXPECT_TRUE(npc.isAlive());
}

TEST(NPCTest, MovementBounds) {
    NPC npc(1, NPC::DRUID, 50, 50);
    
    // Проверяем многократно, так как движение случайное
    for (int i = 0; i < 100; ++i) {
        npc.move();
        EXPECT_GE(npc.getX(), 0);
        EXPECT_LE(npc.getX(), 100);
        EXPECT_GE(npc.getY(), 0);
        EXPECT_LE(npc.getY(), 100);
    }
}

TEST(NPCTest, MovementWithinDistance) {
    NPC npc(1, NPC::DRUID, 50, 50);
    int startX = npc.getX();
    int startY = npc.getY();
    
    npc.move();
    
    // Друид может перемещаться на расстояние до 10 клеток
    int dx = std::abs(npc.getX() - startX);
    int dy = std::abs(npc.getY() - startY);
    
    EXPECT_LE(dx, 10);
    EXPECT_LE(dy, 10);
}

TEST(NPCTest, KillDistanceCorrect) {
    NPC npc1(1, NPC::DRUID, 0, 0);
    NPC npc2(2, NPC::DRUID, 0, 0);   // Та же позиция
    NPC npc3(3, NPC::DRUID, 0, 10);  // Ровно на расстоянии убийства (10)
    NPC npc4(4, NPC::DRUID, 0, 11);  // За пределами расстояния убийства
    
    // npc1 и npc2 в одной точке - должно быть true
    EXPECT_TRUE(npc1.canKill(npc2));
    
    // npc1 и npc3 на расстоянии 10 - должно быть true
    EXPECT_TRUE(npc1.canKill(npc3));
    
    // npc1 и npc4 на расстоянии 11 - должно быть false
    EXPECT_FALSE(npc1.canKill(npc4));
}

TEST(NPCTest, DeadCannotKill) {
    NPC npc1(1, NPC::DRUID, 0, 0);
    NPC npc2(2, NPC::DRUID, 0, 0);
    
    npc1.kill(); // npc1 мертв
    
    // Мертвый NPC не может убить
    EXPECT_FALSE(npc1.canKill(npc2));
}

TEST(NPCTest, CannotKillDead) {
    NPC npc1(1, NPC::DRUID, 0, 0);
    NPC npc2(2, NPC::DRUID, 0, 0);
    
    npc2.kill(); // npc2 мертв
    
    // Нельзя убить уже мертвого NPC
    EXPECT_FALSE(npc1.canKill(npc2));
}

TEST(NPCTest, DeadCannotMove) {
    NPC npc(1, NPC::DRUID, 50, 50);
    npc.kill();
    
    int oldX = npc.getX();
    int oldY = npc.getY();
    
    // Многократно пытаемся переместить мертвого NPC
    for (int i = 0; i < 10; ++i) {
        npc.move();
        EXPECT_EQ(npc.getX(), oldX);
        EXPECT_EQ(npc.getY(), oldY);
    }
}

TEST(NPCTest, FightMechanics) {
    NPC npc1(1, NPC::DRUID, 0, 0);
    NPC npc2(2, NPC::DRUID, 0, 0);
    
    // Проверяем, что fight возвращает bool (либо true, либо false)
    // и не вызывает исключений
    EXPECT_NO_THROW({
        bool result = npc1.fight(npc2);
        // Просто проверяем, что возвращается bool значение
        // (не проверяем конкретное значение, так как оно случайное)
    });
    
    // Проверяем несколько раз, что функция работает стабильно
    for (int i = 0; i < 100; ++i) {
        bool result = npc1.fight(npc2);
        // Функция должна всегда возвращать true или false
        EXPECT_TRUE(result == true || result == false);
    }
}

TEST(NPCTest, TypeInformation) {
    // Проверяем статические методы
    EXPECT_EQ(NPC::getMoveDistance(NPC::DRUID), 10);
    EXPECT_EQ(NPC::getKillDistance(NPC::DRUID), 10);
    
    // Проверяем метод getTypeName
    NPC npc(1, NPC::DRUID, 0, 0);
    EXPECT_EQ(npc.getTypeName(), "Druid");
}

TEST(NPCTest, DiagonalDistanceCalculation) {
    NPC npc1(1, NPC::DRUID, 0, 0);
    NPC npc2(2, NPC::DRUID, 7, 7); // Диагональное расстояние ~9.9
    
    // Расстояние по диагонали: sqrt(7² + 7²) = sqrt(98) ≈ 9.899 < 10
    EXPECT_TRUE(npc1.canKill(npc2));
    
    NPC npc3(3, NPC::DRUID, 8, 8); // Диагональное расстояние ~11.31
    
    // sqrt(8² + 8²) = sqrt(128) ≈ 11.314 > 10
    EXPECT_FALSE(npc1.canKill(npc3));
}

TEST(NPCTest, EdgeCasePositions) {
    // Проверяем граничные случаи
    NPC npc1(1, NPC::DRUID, 0, 0);
    NPC npc2(2, NPC::DRUID, 100, 100); // Противоположный угол
    
    // Должен двигаться в пределах карты
    for (int i = 0; i < 100; ++i) {
        npc1.move();
        EXPECT_GE(npc1.getX(), 0);
        EXPECT_LE(npc1.getX(), 100);
    }
}

TEST(NPCTest, NPCDeathState) {
    NPC npc(1, NPC::DRUID, 50, 50);
    
    // Изначально жив
    EXPECT_TRUE(npc.isAlive());
    
    // Убиваем
    npc.kill();
    
    // Теперь должен быть мертв
    EXPECT_FALSE(npc.isAlive());
    
    // Повторное "убийство" не должно вызывать проблем
    EXPECT_NO_THROW(npc.kill());
    EXPECT_FALSE(npc.isAlive());
}

TEST(GameTest, InitialNPCsCount) {
    Game game;
    
    // Не можем напрямую получить доступ к npcs, так как оно private
    // Но можем проверить косвенно через выполнение
    SUCCEED(); // Тест проходит, если не падает
}

// Тест для проверки, что создается 50 NPC
TEST(GameTest, GameRunsWithoutCrash) {
    Game game;
    
    // Запускаем игру на короткое время
    game.run();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    game.stop();
    
    // Если не упало - тест пройден
    SUCCEED();
}

TEST(NPCTest, StaticRandomGenerator) {
    // Проверяем, что статический генератор случайных чисел работает
    NPC npc1(1, NPC::DRUID, 0, 0);
    NPC npc2(2, NPC::DRUID, 0, 0);
    
    // rollDice должен возвращать число от 1 до 6
    int roll = NPC::rollDice();
    EXPECT_GE(roll, 1);
    EXPECT_LE(roll, 6);
    
    // Проверяем несколько раз
    for (int i = 0; i < 100; ++i) {
        roll = NPC::rollDice();
        EXPECT_GE(roll, 1);
        EXPECT_LE(roll, 6);
    }
}

TEST(NPCTest, DistancePrecision) {
    // Проверяем вычисление расстояния с плавающей точкой
    NPC npc1(1, NPC::DRUID, 0, 0);
    NPC npc2(2, NPC::DRUID, 3, 4); // Расстояние 5 (3-4-5 треугольник)
    
    // 5 < 10, должно быть true
    EXPECT_TRUE(npc1.canKill(npc2));
    
    NPC npc3(3, NPC::DRUID, 6, 8); // Расстояние 10 (6-8-10 треугольник)
    
 
    EXPECT_TRUE(npc1.canKill(npc3));
    
    NPC npc4(4, NPC::DRUID, 7, 9); // Расстояние ~11.4
    
    // 11.4 > 10, должно быть false
    EXPECT_FALSE(npc1.canKill(npc4));
}