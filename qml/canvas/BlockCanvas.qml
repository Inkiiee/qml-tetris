import QtQuick
import "./effect"

Canvas{
    property var ctx
    property var active_blocks: []
    property var fixed_blocks: []
    property var predict_blocks: []
    property int map_x
    property int map_y

    function drawFixedBlock(){
        var block_width = width / map_x;
        var block_height = height / map_y;

        for(var i=0; i < fixed_blocks.length; i++){
            var x = fixed_blocks[i].x * block_width;
            var y = fixed_blocks[i].y * block_height;

            ctx.beginPath();
            ctx.rect(x, y, block_width, block_height);
            ctx.fillStyle = fixed_blocks[i].color;
            ctx.fill();

            ctx.strokeStyle = "gray";
            ctx.lineWidth = 1;
            ctx.stroke();
        }
    }

    function drawActiveBlock(){
        var block_width = width / map_x;
        var block_height = height / map_y;

        for(var i=0; i < active_blocks.length; i++){
            var x = active_blocks[i].x * block_width;
            var y = active_blocks[i].y * block_height;

            ctx.beginPath();
            ctx.rect(x, y, block_width, block_height);
            ctx.fillStyle = active_blocks[i].color;
            ctx.fill();

            ctx.strokeStyle = "gray";
            ctx.lineWidth = 1;
            ctx.stroke();
        }
    }

    function drawPredictBlock(){
        var block_width = width / map_x;
        var block_height = height / map_y;

        for(var i=0; i < predict_blocks.length; i++){
            var x = predict_blocks[i].x * block_width;
            var y = predict_blocks[i].y * block_height;

            ctx.beginPath();
            ctx.rect(x, y, block_width, block_height);
            ctx.fillStyle = "transparent";
            ctx.fill();

            ctx.strokeStyle = predict_blocks[i].color;
            ctx.lineWidth = 2;
            ctx.stroke();
        }
    }

    function directFallEffect(){
        directFallEffectCanvas.startDirectFallEffect(active_blocks, predict_blocks);
    }

    function clearLine(ypos){
        for(var i=0; i<fixed_blocks.length; i++){
            if(fixed_blocks[i].y < ypos)
                fixed_blocks[i].y = fixed_blocks[i].y + 1;
            else if(fixed_blocks[i].y === ypos)
                fixed_blocks[i] = {x: -1, y: -1};
        }
        requestPaint();
    }

    function clearLineEffect(ypos){
        var clear_line = [];
        for(var i=0; i<fixed_blocks.length; i++){
            if(fixed_blocks[i].y === ypos)
                clear_line.push({x: fixed_blocks[i].x, y: fixed_blocks[i].y, color: fixed_blocks[i].color});
        }
        clearLineEffectCanvas.startClearLineEffect(clear_line);
    }

    function setClearLineEffectEndFunc(func){
        clearLineEffectCanvas.end_function = func;
    }

    function setDirectFallEffectEndFunc(func){
        directFallEffectCanvas.end_function = func;
    }

    function setActiveBlock(xpos, ypos, color){
        active_blocks = [];
        for(var i=0; i<xpos.length; i++)
           active_blocks.push({x: xpos[i], y: ypos[i], color: color});

        requestPaint();
    }

    function setPredictBlock(xpos, ypos, color){
        predict_blocks = [];
        for(var i=0; i<xpos.length; i++)
           predict_blocks.push({x: xpos[i], y: ypos[i], color: color});

        requestPaint();
    }

    function addFixedBlock(xpos, ypos, color){
        for(var i=0; i<xpos.length; i++)
            fixed_blocks.push({x: xpos[i], y: ypos[i], color: color});

        requestPaint();
    }

    function initDraw(){
        active_blocks = [];
        fixed_blocks = [];
        predict_blocks = [];

        clearLineEffectCanvas.initDraw();
        directFallEffectCanvas.initDraw();
    }

    onPaint:{
        ctx = getContext("2d");
        ctx.reset();

        drawFixedBlock();
        drawPredictBlock();
        drawActiveBlock();
    }

    ClearLineEffectCanvas{
        id: clearLineEffectCanvas
        anchors.fill: parent
        map_x: parent.map_x
        map_y: parent.map_y
    }

    DirectFallEffectCanvas{
        id: directFallEffectCanvas
        anchors.fill: parent
        map_x: parent.map_x
        map_y: parent.map_y
    }
}
