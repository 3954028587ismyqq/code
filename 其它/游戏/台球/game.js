// 初始化变量
const elt = document.getElementById('calculator');
const calculator = Desmos.GraphingCalculator(elt, {
    keypad: false,
    expressions: false
});

// 游戏参数
const tableWidth = 16;
const tableHeight = 8;
const ballRadius = 0.5;
const damping = 0.9; // 碰撞阻尼系数
const friction = 0.98; // 摩擦力系数
const power = 0.1; // 击球力度系数

// 球对象
const balls = {
    cueBall: {
        x: -4,
        y: 0,
        vx: 0,
        vy: 0,
        color: Desmos.Colors.WHITE,
        isMoving: false
    },
    balls: [
        { x: 4, y: 0, vx: 0, vy: 0, color: Desmos.Colors.RED, isMoving: false },
        { x: 4.5, y: 0.5, vx: 0, vy: 0, color: Desmos.Colors.BLUE, isMoving: false },
        { x: 4.5, y: -0.5, vx: 0, vy: 0, color: Desmos.Colors.GREEN, isMoving: false }
    ]
};

// 游戏状态
let gameState = 'ready'; // ready, aiming, moving
let startPos = null;
let score = 0;

// 初始化游戏
function initGame() {
    // 创建台球桌边界
    calculator.setExpression({
        id: 'table',
        type: 'expression',
        latex: `|x|<${tableWidth/2} \\left\\{ |y|<${tableHeight/2} \\right\\}`,
        color: Desmos.Colors.BROWN
    });
    
    // 创建球袋
    const pockets = [
        { x: -tableWidth/2, y: -tableHeight/2 },
        { x: tableWidth/2, y: -tableHeight/2 },
        { x: -tableWidth/2, y: tableHeight/2 },
        { x: tableWidth/2, y: tableHeight/2 }
    ];
    
    pockets.forEach((pocket, i) => {
        calculator.setExpression({
            id: `pocket${i}`,
            type: 'point',
            latex: `(${pocket.x}, ${pocket.y})`,
            color: Desmos.Colors.BLACK,
            pointSize: 12
        });
    });
    
    // 创建主球
    updateBallExpression('cueBall');
    
    // 创建目标球
    balls.balls.forEach((ball, i) => {
        updateBallExpression(`ball${i}`, ball);
    });
    
    // 重置游戏状态
    score = 0;
    document.getElementById('score').textContent = `得分: ${score}`;
    gameState = 'ready';
}

// 更新球的Desmos表达式
function updateBallExpression(id, ballData = balls.cueBall) {
    calculator.setExpression({
        id: id,
        type: 'point',
        latex: `(${ballData.x}, ${ballData.y})`,
        color: ballData.color,
        pointSize: ballRadius * 10,
        dragMode: Desmos.DragModes.NONE
    });
}

// 获取鼠标在坐标系中的位置
function getMousePos(event) {
    const rect = elt.getBoundingClientRect();
    const x = event.clientX - rect.left;
    const y = event.clientY - rect.top;
    
    // 将屏幕坐标转换为Desmos坐标系
    const mathCoordinates = calculator.mathCoordinates({x: x, y: y});
    return { x: mathCoordinates.x, y: mathCoordinates.y };
}

// 计算击球力度
function calculateForce(startPos, endPos) {
    const dx = startPos.x - endPos.x;
    const dy = startPos.y - endPos.y;
    const distance = Math.sqrt(dx * dx + dy * dy);
    
    // 限制最大力度
    const maxDistance = 5;
    const normalizedDistance = Math.min(distance, maxDistance) / maxDistance;
    
    return {
        x: dx / distance * normalizedDistance,
        y: dy / distance * normalizedDistance
    };
}

// 检测球与边界碰撞
function checkWallCollision(ball) {
    if (ball.x < -tableWidth/2 + ballRadius || ball.x > tableWidth/2 - ballRadius) {
        ball.vx *= -damping;
        ball.x = Math.max(-tableWidth/2 + ballRadius, Math.min(tableWidth/2 - ballRadius, ball.x));
    }
    if (ball.y < -tableHeight/2 + ballRadius || ball.y > tableHeight/2 - ballRadius) {
        ball.vy *= -damping;
        ball.y = Math.max(-tableHeight/2 + ballRadius, Math.min(tableHeight/2 - ballRadius, ball.y));
    }
}

// 检测球与球碰撞
function checkBallCollision(ball1, ball2) {
    const dx = ball1.x - ball2.x;
    const dy = ball1.y - ball2.y;
    const distance = Math.sqrt(dx * dx + dy * dy);
    return distance < 2 * ballRadius;
}

// 解决球与球碰撞
function resolveBallCollision(ball1, ball2) {
    // 计算碰撞法线
    const dx = ball2.x - ball1.x;
    const dy = ball2.y - ball1.y;
    const distance = Math.sqrt(dx * dx + dy * dy);
    const nx = dx / distance;
    const ny = dy / distance;
    
    // 计算相对速度
    const vx = ball2.vx - ball1.vx;
    const vy = ball2.vy - ball1.vy;
    const relativeVelocity = vx * nx + vy * ny;
    
    // 只有在靠近时才碰撞
    if (relativeVelocity > 0) return;
    
    // 计算冲量
    const impulse = (-(1 + damping) * relativeVelocity) / 2;
    
    // 应用冲量
    ball1.vx -= impulse * nx;
    ball1.vy -= impulse * ny;
    ball2.vx += impulse * nx;
    ball2.vy += impulse * ny;
    
    // 防止球体重叠
    const overlap = 2 * ballRadius - distance;
    ball1.x -= overlap * nx * 0.5;
    ball1.y -= overlap * ny * 0.5;
    ball2.x += overlap * nx * 0.5;
    ball2.y += overlap * ny * 0.5;
}

// 检测球是否进袋
function checkPocket(ball) {
    const pockets = [
        { x: -tableWidth/2, y: -tableHeight/2 },
        { x: tableWidth/2, y: -tableHeight/2 },
        { x: -tableWidth/2, y: tableHeight/2 },
        { x: tableWidth/2, y: tableHeight/2 }
    ];
    
    for (const pocket of pockets) {
        const dx = ball.x - pocket.x;
        const dy = ball.y - pocket.y;
        const distance = Math.sqrt(dx * dx + dy * dy);
        
        if (distance < ballRadius * 1.5) {
            return true;
        }
    }
    return false;
}

// 更新球位置
function updateBallPosition(ball) {
    // 应用摩擦力
    ball.vx *= friction;
    ball.vy *= friction;
    
    // 停止微小运动
    if (Math.abs(ball.vx) < 0.001) ball.vx = 0;
    if (Math.abs(ball.vy) < 0.001) ball.vy = 0;
    
    // 更新位置
    ball.x += ball.vx;
    ball.y += ball.vy;
    
    // 检测边界碰撞
    checkWallCollision(ball);
    
    // 更新移动状态
    ball.isMoving = ball.vx !== 0 || ball.vy !== 0;
}

// 检查所有球是否停止
function allBallsStopped() {
    if (balls.cueBall.isMoving) return false;
    
    for (const ball of balls.balls) {
        if (ball.isMoving) return false;
    }
    
    return true;
}

// 游戏主循环
function gameLoop() {
    let anyBallMoving = false;
    
    // 更新主球位置
    if (balls.cueBall.vx !== 0 || balls.cueBall.vy !== 0) {
        updateBallPosition(balls.cueBall);
        updateBallExpression('cueBall');
        anyBallMoving = true;
    }
    
    // 更新目标球位置
    balls.balls.forEach((ball, i) => {
        if (ball.vx !== 0 || ball.vy !== 0) {
            updateBallPosition(ball);
            updateBallExpression(`ball${i}`, ball);
            anyBallMoving = true;
        }
    });
    
    // 检测球与球碰撞
    for (let i = 0; i < balls.balls.length; i++) {
        // 主球与目标球碰撞
        if (checkBallCollision(balls.cueBall, balls.balls[i])) {
            resolveBallCollision(balls.cueBall, balls.balls[i]);
        }
        
        // 目标球之间碰撞
        for (let j = i + 1; j < balls.balls.length; j++) {
            if (checkBallCollision(balls.balls[i], balls.balls[j])) {
                resolveBallCollision(balls.balls[i], balls.balls[j]);
            }
        }
    }
    
    // 检测球进袋
    balls.balls = balls.balls.filter((ball, i) => {
        if (checkPocket(ball)) {
            score += 10;
            document.getElementById('score').textContent = `得分: ${score}`;
            calculator.removeExpression({ id: `ball${i}` });
            return false;
        }
        return true;
    });
    
    // 检测主球进袋
    if (checkPocket(balls.cueBall)) {
        calculator.setExpression({
            id: 'message',
            type: 'text',
            text: '主球进袋！点击重置',
            color: Desmos.Colors.RED
        });
        gameState = 'ready';
        return;
    }
    
    // 更新游戏状态
    if (gameState === 'moving' && !anyBallMoving) {
        gameState = 'ready';
    }
    
    requestAnimationFrame(gameLoop);
}

// 事件监听
elt.addEventListener('mousedown', function(e) {
    if (gameState !== 'ready') return;
    
    startPos = getMousePos(e);
    gameState = 'aiming';
});

elt.addEventListener('mouseup', function(e) {
    if (gameState !== 'aiming') return;
    
    const endPos = getMousePos(e);
    const force = calculateForce(startPos, endPos);
    
    // 应用力度到主球
    balls.cueBall.vx = force.x * power;
    balls.cueBall.vy = force.y * power;
    balls.cueBall.isMoving = true;
    
    gameState = 'moving';
});

document.getElementById('resetBtn').addEventListener('click', function() {
    calculator.removeExpression({ id: 'message' });
    initGame();
});

// 开始游戏
initGame();
gameLoop();
