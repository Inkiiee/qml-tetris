import QtQuick

Canvas{
    property var ctx
    property var walls: []
    property var empty: []
    property int map_x
    property int map_y

    function drawMap(){
        var block_width = width / map_x;
        var block_height = height / map_y;

        for(var i=0; i < walls.length; i++){
            var x = walls[i].x * block_width;
            var y = walls[i].y * block_height;

            ctx.beginPath();
            ctx.rect(x, y, block_width, block_height);
            ctx.fillStyle = "gray";
            ctx.fill();

            ctx.strokeStyle = "dark gray";
            ctx.lineWidth = 1;
            ctx.stroke();
        }

        for(i=0; i < empty.length; i++){
            x = empty[i].x * block_width;
            y = empty[i].y * block_height;

            ctx.beginPath();
            ctx.rect(x + block_width - (block_width / 10), y + block_height - (block_height/10), block_width/10, block_height/10);
            ctx.fillStyle = "gray";
            ctx.fill();
        }
    }

    function initDraw(){
        walls = [];
        empty = [];
    }

    function setMap(map_data){
        for(var y=0; y < map_y; y++){
            for(var x=0; x < map_x; x++){
                if(map_data[y * map_x + x] === 0)
                    empty.push({"x": x, "y": y});
                else
                    walls.push({"x": x, "y": y});
            }
        }

        requestPaint();
    }

    onPaint: {
        ctx = getContext("2d");
        ctx.reset();

        drawMap();
    }
}
