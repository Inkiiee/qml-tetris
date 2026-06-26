import QtQuick

Canvas{
    property var ctx
    property int map_x
    property int map_y
    property var routes: []
    property var end_function:null

    function startDirectFallEffect(cur, predict){
        if(!predict[0] || !cur[0]){
            if(end_function)
                end_function();
            return;
        }

        var block_layer = predict[0].y - cur[0].y + 1;

        routes = [];
        for(var i=0; i<block_layer; i++){
            var route = [];
            for(var j=0; j<cur.length; j++)
                route.push({x: cur[j].x, y: cur[j].y + i, color: cur[j].color, alpha: (i+1.0)/block_layer});
            routes.push(route);
        }

        effectTimer.start();
    }

    function runDriectFallEffect(){
        var block_width = width / map_x;
        var block_height = height / map_y;
        for(var i=0; i<routes.length; i++){
            var route = routes[i];
            for(var j=0; j<route.length; j++){
                var x = route[j].x * block_width;
                var y = route[j].y * block_height;

                ctx.fillStyle = route[j].color;
                ctx.globalAlpha = route[j].alpha * 0.5;
                ctx.fillRect(x, y, block_width, block_height);
            }
        }
        routes.shift();

        if(routes.length <= 0){
            ctx.globalAlpha = 1.0;
            effectTimer.stop();
            ctx.reset();
            if(end_function){
                end_function();
                end_function = null;
            }
            requestPaint();
        }
    }

    function initDraw(){
        routes = [];
    }

    Timer{
        id: effectTimer
        interval: 16
        repeat: true

        onTriggered: {
            requestPaint();
        }
    }

    onPaint: {
        ctx = getContext("2d");
        ctx.reset();

        if(routes.length > 0)
            runDriectFallEffect();
    }
}
