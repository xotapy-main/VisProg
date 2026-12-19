import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: win
    width: 1180
    height: 780
    minimumWidth: 900
    minimumHeight: 650
    visible: true
    title: "Расписание дополнительных занятий"
    color: "#F4F6FA"

    property string editingId: ""
    property string toastText: ""

    function showToast(t) {
        toastText = t
        toast.open()
        toastTimer.restart()
    }

    Timer {
        id: toastTimer
        interval: 3000
        onTriggered: toast.close()
    }

    Connections {
        target: scheduleModel
        function onMessage(text) { win.showToast(text) }
    }
    Connections {
        target: exportManager
        function onMessage(text) { win.showToast(text) }
    }
    Connections {
        target: reminderManager
        function onReminder(text) { win.showToast("Напоминание: " + text) }
    }

    header: ToolBar {
        background: Rectangle { color: "white" }
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 22
            anchors.rightMargin: 22
            Label { text: "Детское расписание"; font.pixelSize: 22; font.bold: true; color: "#24324A" }
            Item { Layout.fillWidth: true }
            Label { text: "Локальное сохранение включено"; color: "#738099"; font.pixelSize: 12 }
            Button { text: "Экспорт"; onClicked: exportManager.exportJson() }
            Button { text: "Импорт"; onClicked: exportManager.importJson("") }
        }
    }

    Drawer {
        id: childDrawer
        width: 300
        height: win.height
        edge: Qt.LeftEdge
        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20
            Label { text: "Дети"; font.pixelSize: 22; font.bold: true }
            Repeater {
                model: scheduleModel.childProfiles
                delegate: Button {
                    Layout.fillWidth: true
                    text: modelData.name + " · " + modelData.age + " лет"
                    highlighted: scheduleModel.selectedChildId === modelData.id
                    onClicked: { scheduleModel.selectedChildId = modelData.id; childDrawer.close() }
                }
            }
            Item { Layout.fillHeight: true }
            Label { text: "Добавить ребёнка"; font.bold: true }
            TextField { id: childName; Layout.fillWidth: true; placeholderText: "Имя" }
            TextField { id: childAge; Layout.fillWidth: true; placeholderText: "Возраст" }
            Button {
                Layout.fillWidth: true; text: "Добавить"
                onClicked: { scheduleModel.addChild(childName.text, childAge.text); childName.clear(); childAge.clear() }
            }
        }
    }

    Dialog {
        id: lessonDialog
        modal: true
        anchors.centerIn: parent
        width: 520
        title: editingId === "" ? "Новое занятие" : "Редактировать занятие"
        standardButtons: Dialog.Save | Dialog.Cancel
        property bool repeating: false
        onAccepted: {
            if (editingId === "") {
                scheduleModel.addLesson(scheduleModel.selectedChildId, fTitle.text, fSubject.text,
                    fTeacher.editText, fDate.text, fStart.text, fEnd.text, fPlace.text, fDirection.currentText,
                    repeatBox.checked, fUntil.text)
            } else {
                scheduleModel.updateLesson(editingId, fTitle.text, fSubject.text, fTeacher.editText,
                    fDate.text, fStart.text, fEnd.text, fPlace.text, fDirection.currentText)
            }
            editingId = ""
        }
        onRejected: editingId = ""
        contentItem: Flickable {
            implicitHeight: Math.min(formColumn.implicitHeight, 560)
            contentHeight: formColumn.implicitHeight
            clip: true
            ColumnLayout {
                id: formColumn
                width: parent.width
                spacing: 9
                TextField { id: fTitle; Layout.fillWidth: true; placeholderText: "Название занятия" }
                TextField { id: fSubject; Layout.fillWidth: true; placeholderText: "Предмет" }
                Label { text: "Преподаватель (выберите из списка или введите вручную)"; color: "#738099"; font.pixelSize: 12 }
                ComboBox {
                    id: fTeacher
                    Layout.fillWidth: true
                    editable: true
                    model: scheduleModel.teachers
                    textRole: "name"
                }
                TextField { id: fDate; Layout.fillWidth: true; placeholderText: "Дата ГГГГ-ММ-ДД (например 2026-12-15)" }
                RowLayout {
                    TextField { id: fStart; Layout.fillWidth: true; placeholderText: "Начало ЧЧ:ММ" }
                    TextField { id: fEnd; Layout.fillWidth: true; placeholderText: "Конец ЧЧ:ММ" }
                }
                TextField { id: fPlace; Layout.fillWidth: true; placeholderText: "Место проведения" }
                ComboBox { id: fDirection; Layout.fillWidth: true; model: ["Образование", "Спорт", "Музыка", "Творчество", "Языки", "Другое"] }
                CheckBox { id: repeatBox; text: "Повторять еженедельно"; enabled: editingId === "" }
                TextField { id: fUntil; Layout.fillWidth: true; placeholderText: "Повторять до даты ГГГГ-ММ-ДД"; enabled: repeatBox.checked && editingId === "" }
            }
        }
    }

    Dialog {
        id: teacherDialog
        modal: true
        anchors.centerIn: parent
        title: "Добавить преподавателя"
        standardButtons: Dialog.Save | Dialog.Cancel
        contentItem: ColumnLayout {
            TextField { id: teacherName; Layout.fillWidth: true; placeholderText: "ФИО преподавателя" }
            TextField { id: teacherSubject; Layout.fillWidth: true; placeholderText: "Предмет" }
            TextField { id: teacherPhone; Layout.fillWidth: true; placeholderText: "Телефон (необязательно)" }
        }
        onAccepted: {
            scheduleModel.addTeacher(teacherName.text, teacherSubject.text, teacherPhone.text)
            teacherName.clear(); teacherSubject.clear(); teacherPhone.clear()
        }
    }

    Dialog {
        id: teacherListDialog
        modal: true
        anchors.centerIn: parent
        width: 520
        title: "Преподаватели"
        standardButtons: Dialog.Close
        contentItem: Flickable {
            implicitHeight: Math.min(teachersColumn.implicitHeight, 480)
            contentHeight: teachersColumn.implicitHeight
            boundsBehavior: Flickable.StopAtBounds
            clip: true
            ColumnLayout {
                id: teachersColumn
                width: parent.width
                spacing: 8
                Repeater {
                    model: scheduleModel.teachers
                    delegate: Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 52
                        radius: 8; color: "#F3F6FB"
                        RowLayout {
                            anchors.fill: parent; anchors.margins: 10
                            ColumnLayout {
                                Layout.fillWidth: true
                                spacing: 2
                                Label { text: modelData.name; font.bold: true; Layout.fillWidth: true; elide: Text.ElideRight }
                                Label { text: modelData.subject; color: "#738099"; Layout.fillWidth: true; elide: Text.ElideRight }
                            }
                        }
                    }
                }
            }
        }
    }

    function openNewLesson() {
        editingId = ""
        fTitle.text = ""; fSubject.text = ""; fTeacher.editText = ""
        fDate.text = Qt.formatDate(new Date(), "yyyy-MM-dd")
        fStart.text = ""; fEnd.text = ""; fPlace.text = ""; fDirection.currentIndex = 0
        repeatBox.checked = false; fUntil.text = ""
        lessonDialog.open()
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 22
        spacing: 16

        RowLayout {
            spacing: 10
            Button { text: "☰ Дети"; onClicked: childDrawer.open() }
            Label { text: "Расписание"; font.pixelSize: 26; font.bold: true; color: "#24324A" }
            Item { Layout.fillWidth: true }
            Button { text: "Преподаватели"; onClicked: teacherListDialog.open() }
            Button { text: "+ Преподаватель"; onClicked: teacherDialog.open() }
            Button {
                text: "+ Добавить занятие"
                highlighted: true
                onClicked: win.openNewLesson()
            }
        }

        RowLayout {
            spacing: 10
            TextField {
                id: searchField
                Layout.fillWidth: true
                placeholderText: "Поиск по занятию, предмету, преподавателю или месту..."
                onTextChanged: scheduleModel.searchText = text
            }
            ComboBox {
                id: directionFilter
                model: ["Все направления", "Образование", "Спорт", "Музыка", "Творчество", "Языки", "Другое"]
                onActivated: scheduleModel.directionFilter = currentText
            }
            Button {
                text: "Сбросить"
                onClicked: {
                    searchField.clear()
                    directionFilter.currentIndex = 0
                    scheduleModel.clearFilters()
                }
            }
            Button { text: "↶ Отменить"; onClicked: scheduleModel.undo() }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            radius: 16
            color: "white"
            border.color: "#E6EAF1"
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 18
                RowLayout {
                    Label { text: "Все занятия выбранного ребёнка"; font.pixelSize: 17; font.bold: true }
                    Item { Layout.fillWidth: true }
                    Label { text: lessonList.count + " всего"; color: "#738099" }
                }
                ListView {
                    id: lessonList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    spacing: 9
                    model: scheduleModel
                    delegate: Rectangle {
                        width: lessonList.width
                        height: 94
                        radius: 12
                        color: "#F7F9FC"
                        border.color: "#E9EDF4"
                        RowLayout {
                            anchors.fill: parent
                            anchors.margins: 14
                            Rectangle {
                                width: 5; Layout.fillHeight: true; radius: 3
                                color: direction === "Спорт" ? "#35A77A" : direction === "Музыка" ? "#9875D5" : direction === "Творчество" ? "#E5A34A" : "#5795D6"
                            }
                            ColumnLayout {
                                Layout.fillWidth: true
                                Label { text: title; font.pixelSize: 16; font.bold: true; color: "#24324A" }
                                Label { text: subject + " · " + teacher; color: "#65738A" }
                                Label { text: date + "   " + startTime + "–" + endTime + "   ·   " + place; color: "#7C879A"; font.pixelSize: 12 }
                            }
                            Label { text: direction; color: "#59708D"; font.pixelSize: 12 }
                            Button {
                                text: "Изменить"
                                onClicked: {
                                    editingId = lessonId
                                    fTitle.text = title; fSubject.text = subject; fTeacher.editText = teacher
                                    fDate.text = date; fStart.text = startTime; fEnd.text = endTime
                                    fPlace.text = place; fDirection.currentIndex = Math.max(0, fDirection.find(direction))
                                    repeatBox.checked = false; fUntil.text = ""
                                    lessonDialog.open()
                                }
                            }
                            Button { text: "Удалить"; onClicked: scheduleModel.removeLesson(lessonId) }
                        }
                    }
                    Label {
                        anchors.centerIn: parent
                        visible: lessonList.count === 0
                        text: "Занятий пока нет. Нажмите «Добавить занятие»."
                        color: "#8994A6"
                    }
                }
            }
        }

        RowLayout {
            Label { text: "Напоминания проверяются автоматически за минуту до занятия"; color: "#7C879A"; font.pixelSize: 12 }
            Item { Layout.fillWidth: true }
            Switch { text: "Напоминания"; checked: reminderManager.enabled; onToggled: reminderManager.enabled = checked }
        }
    }

    Popup {
        id: toast
        anchors.centerIn: parent
        width: 420
        height: 64
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
        background: Rectangle { radius: 10; color: "#26364F" }
        contentItem: Label { text: win.toastText; color: "white"; horizontalAlignment: Text.AlignHCenter; verticalAlignment: Text.AlignVCenter; wrapMode: Text.WordWrap }
    }
}
