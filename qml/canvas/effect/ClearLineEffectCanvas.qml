import QtQuick

Canvas{
    property var ctx
    property var blocks: []
    property int map_x
    property int map_y
    property int clear_line_repeat: -1
    property var end_function: null

    function startClearLineEffect(fixed){
        blocks = fixed;
        clear_line_repeat = 15;
        effectTimer.start();
    }

    function runClearLineEffect(){
        if(clear_line_repeat <= 0){
            clear_line_repeat = -1;
            effectTimer.stop();
            ctx.globalAlpha = 1.0;

            if(end_function){
                end_function();
                end_function = null;
            }
            requestPaint();
            return;
        }

        var is_fill = clear_line_repeat % 2 === 0;

        var block_width = width / map_x;
        var block_height = height / map_y;
        for(var i=0; i<blocks.length; i++){
            var x = blocks[i].x * block_width;
            var y = blocks[i].y * block_height;

            ctx.globalAlpha = 0.5;
            ctx.fillStyle = is_fill ? "black" : blocks[i].color;
            ctx.fillRect(x, y, block_width, block_height);
        }

        clear_line_repeat = clear_line_repeat - 1;
    }

    function initDraw(){
        blocks = [];
    }

    Timer{
        id: effectTimer
        interval: 33
        repeat: true

        onTriggered: {
            requestPaint();
        }
    }

    onPaint: {
        ctx = getContext("2d");
        ctx.reset();

        if(clear_line_repeat >= 0)
            runClearLineEffect();
    }
}
