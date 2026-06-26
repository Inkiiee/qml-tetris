import QtQuick
import GameController 1.0
import "./canvas"

Window {
    width: 640
    height: 480
    visible: true
    title: qsTr("Hello World")

    property var fixed_blocks: []
    property var active_blocks: []
    property var walls: []
    property var empty: []

    GameController{
        id: controller
        property int map_x: 0
        property int map_y: 0

        onGameOver: {
            dropTimer.stop();
            keyInputer.is_wait = true;
        }
        onFixedBlock: (xpos, ypos, color) => {
            blockCanvas.addFixedBlock(xpos, ypos, color);
        }
        onMapInit: (x_size, y_size, map_data) => {
            map_x = x_size;
            map_y = y_size;

            blockCanvas.initDraw();
            mapCanvas.initDraw();
            nextBlockCanvas.initDraw();

            mapCanvas.setMap(map_data);
            dropTimer.start();
        }
        onClearLine: (ypos) => {
            dropTimer.stop();
            keyInputer.is_wait = true;
            blockCanvas.setClearLineEffectEndFunc(()=>{
                dropTimer.start();
                keyInputer.is_wait = false;
            });
            blockCanvas.clearLineEffect(ypos);
            blockCanvas.clearLine(ypos);
        }
        onActiveBlock: (xpos, ypos, color) => {
            blockCanvas.setActiveBlock(xpos, ypos, color);
        }
        onNextBlock: (xpos, ypos, color)=>{
            nextBlockCanvas.setNextBlock(xpos, ypos, color);
        }
        onPredictedBlock: (xpos, ypos, color) => {
            blockCanvas.setPredictBlock(xpos, ypos, color);
        }
        onDirectFall: {
            dropTimer.stop();
            keyInputer.is_wait = true;
            blockCanvas.setDirectFallEffectEndFunc(()=>{
                dropTimer.start();
                keyInputer.is_wait = false;
            });
            blockCanvas.directFallEffect();
            blockCanvas.setActiveBlock([], [], "");
            blockCanvas.requestPaint();
        }
        Component.onCompleted: {
            controller.start_game(10, 20);
        }
    }

    Rectangle{
        id: gamePanel
        anchors{
            top: parent.top
            left: parent.left
            bottom: parent.bottom

            topMargin: 5
            leftMargin: 5
            bottomMargin: 5
        }
        width: height / (controller.map_y / controller.map_x)
        color: "black"

        MapCanvas{
            id: mapCanvas
            anchors.fill: parent
            map_x: controller.map_x
            map_y: controller.map_y
        }

        BlockCanvas{
            id: blockCanvas
            anchors.fill: parent
            map_x: controller.map_x
            map_y: controller.map_y
        }
    }

    Rectangle{
        id: uiPanel
        anchors{
            left: gamePanel.right
            top: parent.top
            bottom: parent.bottom
            right: parent.right

            topMargin: 5
            leftMargin: 5
            bottomMargin: 5
            rightMargin: 5
        }

        Rectangle{
            id: nextBlockView
            anchors{
                top: parent.top
                left: parent.left
                topMargin: 30
                leftMargin: 10
            }
            width: blockCanvas.width / controller.map_x * 5
            height: blockCanvas.height / controller.map_y * 5
            border.color: "gray"

            NextBlockCanvas{
                id: nextBlockCanvas
                anchors.fill: parent
                block_width: blockCanvas.width / controller.map_x
                block_height: blockCanvas.height / controller.map_y
            }
        }
    }

    Timer{
        id: dropTimer
        interval: 300
        repeat: true

        onTriggered: {
            controller.drop_block();
        }
    }

    Item{
        id: keyInputer
        anchors.fill: parent
        focus: true
        property bool is_wait: false;

        Keys.onPressed:(event)=>{
            if(is_wait)
                return;

            if(event.key === Qt.Key_Left)
                controller.user_input(1);
            else if(event.key === Qt.Key_Right)
                controller.user_input(0);
            else if(event.key === Qt.Key_Down)
                controller.user_input(2);
            else if(event.key === Qt.Key_Space)
                controller.user_input(3);
            else if(event.key === Qt.Key_Return)
                controller.user_input(4);
        }
    }
}
