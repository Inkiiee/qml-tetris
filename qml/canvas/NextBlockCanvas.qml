import QtQuick

Canvas{
    property var ctx
    property var next_blocks: []
    property real block_width
    property real block_height

    function drawNextBlock(){
        for(var i=0; i < next_blocks.length; i++){
            var x = (next_blocks[i].x + 2)* block_width;
            var y = (next_blocks[i].y + 2) * block_height;

            ctx.beginPath();
            ctx.rect(x, y, block_width, block_height);
            ctx.fillStyle = next_blocks[i].color;
            ctx.fill();

            ctx.strokeStyle = "dark " + next_blocks[i].color;
            ctx.lineWidth = 0.5;
            ctx.stroke();
        }
    }

    function setNextBlock(xpos, ypos, color){
        next_blocks = [];
        for(var i=0; i<xpos.length; i++)
           next_blocks.push({x: xpos[i], y: ypos[i], color: color});

        requestPaint();
    }

    function initDraw(){
        next_blocks = [];
    }

    onPaint:{
        ctx = getContext("2d");
        ctx.reset();

        drawNextBlock();
    }
}
