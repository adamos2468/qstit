// Moving between the lines in manual mode, the way an operator does it.
//
// Each test opens play.txt in a fresh Qstit window (without a display), then
// sends real mouse clicks and key presses to the grid and checks the line on
// the projection screen after each one. In manual mode every arrow press
// alternates between showing a line and a blank screen, and an arrow press
// after a blank shows the next or previous line, or brings back the same line
// when the direction is reversed.
//
// Grid row n holds line n of play.txt.

#include <QtTest>
#include <QtWidgets>

#include "QSTit_winMain.h"
#include "QSTit_diaGrid.h"

class NavigationTest : public QObject
{
    Q_OBJECT

private:
    QTemporaryDir home;
    QStringList lines;
    QTimer modals;
    QString gotoLine;           // the answer for the next "go to line" dialog
    QStringList messages;       // messages that came up unasked: each one is a failure
    winMain *w=nullptr;

    QString screen() const {return w->objRow1.text;}
    QString line(int row) const {return lines.at(row-1);}

    void click(int row)
    {
        QTableWidgetItem *item=w->griText->item(row,3);
        w->griText->scrollToItem(item);
        QApplication::processEvents();
        QTest::mouseClick(w->griText->viewport(),Qt::LeftButton,Qt::NoModifier,
                          w->griText->visualItemRect(item).center());
    }
    void down() {QTest::keyClick(w->griText,Qt::Key_Down);}
    void up()   {QTest::keyClick(w->griText,Qt::Key_Up);}
    void goTo(int row)
    {
        gotoLine=QString::number(row);
        QTest::keyClick(w->griText,Qt::Key_G,Qt::ControlModifier);
    }
    // Walk down with the arrows until <row> is on screen
    void walkTo(int row)
    {
        down();
        while (w->griText->currentRow()<row || screen().isEmpty()) down();
        QCOMPARE(screen(),line(row));
    }

    // Answers the dialogs that open while the tests run, from their own event
    // loop: the settings question when a file opens, and "go to line"
    void handleModals()
    {
        QWidget *m=QApplication::activeModalWidget();
        if (!m) return;
        if (!m->findChildren<QRadioButton*>().isEmpty())
        {
            m->findChild<QPushButton*>()->click();      // keep the pre-selected settings
            return;
        }
        QLineEdit *edit=m->findChild<QLineEdit*>();
        if (edit && !gotoLine.isEmpty())
        {
            edit->setText(gotoLine);
            gotoLine.clear();
            QTest::keyClick(edit,Qt::Key_Return);
            return;
        }
        QStringList texts;
        for (QLabel *l : m->findChildren<QLabel*>()) if (!l->text().isEmpty()) texts<<l->text();
        messages<<texts.join(" / ");
        if (QDialog *d=qobject_cast<QDialog*>(m)) d->reject();
        else m->close();
    }

private slots:
    void initTestCase()
    {
        // Qstit keeps its settings in ~/.qstit: use a fresh home folder
        QVERIFY(home.isValid());
        qputenv("HOME",home.path().toLocal8Bit());

        QFile f(QFINDTESTDATA("play.txt"));
        QVERIFY(f.open(QIODevice::ReadOnly|QIODevice::Text));
        lines=QString::fromUtf8(f.readAll()).split('\n');

        connect(&modals,&QTimer::timeout,this,&NavigationTest::handleModals);
        modals.start(20);
    }

    void init()
    {
        messages.clear();
        w=new winMain;
        w->fFileDialRepo(QFINDTESTDATA("play.txt"));
        QApplication::processEvents();
        QVERIFY(w->gManu);
        QCOMPARE(w->griText->rowCount(),lines.size()+1);
    }

    void cleanup()
    {
        delete w;
        w=nullptr;
        QVERIFY2(messages.isEmpty(),qPrintable("unexpected message: "+messages.join(" | ")));
    }

    void arrowsAlternateLinesAndBlanks()
    {
        down(); QCOMPARE(screen(),line(1));
        down(); QCOMPARE(screen(),QString());
        down(); QCOMPARE(screen(),line(2));
        up();   QCOMPARE(screen(),QString());
        up();   QCOMPARE(screen(),line(1));
    }

    // Reversing on the blank brings back the line that was shown
    void blankAndBackAfterArrows()
    {
        walkTo(10);
        down(); QCOMPARE(screen(),QString());
        up();   QCOMPARE(screen(),line(10));
        up();   QCOMPARE(screen(),QString());
        down(); QCOMPARE(screen(),line(10));
    }

    // The bug Annette reported: after a click, blank and back showed the line
    // last reached with the arrows instead of the one clicked
    void clickThenBlankAndBackDown()
    {
        walkTo(4);
        click(40); QCOMPARE(screen(),line(40));
        down();    QCOMPARE(screen(),QString());
        up();      QCOMPARE(screen(),line(40));
    }

    void clickThenBlankAndBackUp()
    {
        walkTo(4);
        click(40); QCOMPARE(screen(),line(40));
        up();      QCOMPARE(screen(),QString());
        down();    QCOMPARE(screen(),line(40));
    }

    void clickRightAfterOpening()
    {
        click(40); QCOMPARE(screen(),line(40));
        down();    QCOMPARE(screen(),QString());
        up();      QCOMPARE(screen(),line(40));
    }

    void clickWhileTheScreenIsBlank()
    {
        walkTo(4);
        down();    QCOMPARE(screen(),QString());
        click(40); QCOMPARE(screen(),line(40));
        down();    QCOMPARE(screen(),QString());
        up();      QCOMPARE(screen(),line(40));
    }

    void twoClicksInARow()
    {
        walkTo(4);
        click(40); click(45); QCOMPARE(screen(),line(45));
        down();               QCOMPARE(screen(),QString());
        up();                 QCOMPARE(screen(),line(45));
    }

    void clickThenWalkOn()
    {
        click(40);
        down(); QCOMPARE(screen(),QString());
        down(); QCOMPARE(screen(),line(41));
        down(); QCOMPARE(screen(),QString());
        down(); QCOMPARE(screen(),line(42));
    }

    void clickThenWalkBack()
    {
        click(40);
        up(); QCOMPARE(screen(),QString());
        up(); QCOMPARE(screen(),line(39));
        up(); QCOMPARE(screen(),QString());
        up(); QCOMPARE(screen(),line(38));
    }

    void goToLineThenBlankAndBack()
    {
        walkTo(4);
        goTo(40); QCOMPARE(screen(),line(40));
        down();   QCOMPARE(screen(),QString());
        up();     QCOMPARE(screen(),line(40));
    }
};

QTEST_MAIN(NavigationTest)
#include "navigation.moc"
