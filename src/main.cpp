#include <QAudioOutput>
#include <QAbstractItemModel>
#include <QApplication>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QFileDialog>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QKeySequence>
#include <QLabel>
#include <QListWidget>
#include <QMimeData>
#include <QMainWindow>
#include <QMediaPlayer>
#include <QPushButton>
#include <QRandomGenerator>
#include <QShortcut>
#include <QSlider>
#include <QTime>
#include <QVBoxLayout>
#include <QWidget>

class FinalReverbPlayer final : public QMainWindow {
public:
    FinalReverbPlayer() {
        setWindowTitle("FINAL REVERB  /  PERSONAL AUDIO");
        setMinimumSize(720, 660);
        resize(820, 760);
        setAcceptDrops(true);
        setStyleSheet(R"(
            QMainWindow, QWidget#shell { background: #d7d0bc; color: #25231e; }
            QWidget#shell { border: 1px solid #aaa28e; }
            QLabel#brand { color: #26241f; font-size: 15px; font-weight: 900; letter-spacing: 3px; }
            QLabel#edition { color: #777262; font-size: 9px; letter-spacing: 2px; }
            QLabel#screen {
                background: #202923; color: #c6d5aa; border: 2px solid #a69e8a;
                border-radius: 4px; padding: 17px; font-family: monospace;
            }
            QLabel#track { color: #e0e9ce; font-size: 18px; font-weight: 700; }
            QLabel#artist { color: #9bab87; font-size: 11px; }
            QLabel#clock { color: #b7c59f; font-family: monospace; font-size: 11px; }
            QLabel#section { color: #777262; font-size: 9px; font-weight: 800; letter-spacing: 2px; }
            QPushButton {
                background: #eee9dc; color: #302e27; border: 1px solid #aaa28e;
                border-bottom: 3px solid #9b9380; border-radius: 4px;
                padding: 9px 13px; font-size: 10px; font-weight: 800;
            }
            QPushButton:hover { background: #faf6ea; }
            QPushButton:pressed { border-bottom-width: 1px; padding-top: 11px; }
            QPushButton#play { background: #a64e3c; color: #fff7eb; border-color: #853d30; }
            QPushButton#play:hover { background: #b65a46; }
            QPushButton#toggle:checked { background: #65704f; color: #f5f2e7; }
            QListWidget {
                background: #eee9dc; alternate-background-color: #e5dfcf;
                border: 1px solid #b5ad99; padding: 4px; outline: 0;
            }
            QListWidget::item { padding: 9px 7px; border-bottom: 1px solid #d6cfbd; }
            QListWidget::item:selected { background: #65704f; color: #fff; }
            QSlider::groove:horizontal { height: 4px; background: #aaa28e; border-radius: 2px; }
            QSlider::sub-page:horizontal { background: #a64e3c; border-radius: 2px; }
            QSlider::handle:horizontal {
                width: 13px; margin: -5px 0; border-radius: 7px;
                background: #f8f3e7; border: 2px solid #a64e3c;
            }
        )");

        player_ = new QMediaPlayer(this);
        audio_ = new QAudioOutput(this);
        player_->setAudioOutput(audio_);
        audio_->setVolume(0.72);

        auto *shell = new QWidget;
        shell->setObjectName("shell");
        auto *layout = new QVBoxLayout(shell);
        layout->setContentsMargins(28, 24, 28, 24);
        layout->setSpacing(15);

        auto *masthead = new QHBoxLayout;
        auto *brand = new QLabel("FINAL REVERB");
        brand->setObjectName("brand");
        auto *edition = new QLabel("STEREO  /  MODEL 01");
        edition->setObjectName("edition");
        edition->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
        masthead->addWidget(brand);
        masthead->addStretch();
        masthead->addWidget(edition);
        layout->addLayout(masthead);

        auto *rule = new QWidget;
        rule->setFixedHeight(1);
        rule->setStyleSheet("background:#aaa28e;");
        layout->addWidget(rule);

        auto *display = new QWidget;
        display->setObjectName("screen");
        auto *displayLayout = new QVBoxLayout(display);
        displayLayout->setContentsMargins(16, 13, 16, 13);
        displayLayout->setSpacing(5);
        auto *displayTop = new QHBoxLayout;
        auto *source = new QLabel("NOW PLAYING");
        source->setStyleSheet("color:#9bab87;font-size:9px;font-weight:800;letter-spacing:2px;");
        auto *stereo = new QLabel("●  STEREO");
        stereo->setStyleSheet("color:#9bab87;font-size:9px;letter-spacing:1px;");
        displayTop->addWidget(source);
        displayTop->addStretch();
        displayTop->addWidget(stereo);
        trackLabel_ = new QLabel("Nothing in the queue");
        trackLabel_->setObjectName("track");
        artistLabel_ = new QLabel("Add some music to get started");
        artistLabel_->setObjectName("artist");
        displayLayout->addLayout(displayTop);
        displayLayout->addWidget(trackLabel_);
        displayLayout->addWidget(artistLabel_);
        layout->addWidget(display);

        auto *timeline = new QHBoxLayout;
        elapsedLabel_ = new QLabel("00:00");
        durationLabel_ = new QLabel("00:00");
        elapsedLabel_->setObjectName("clock");
        durationLabel_->setObjectName("clock");
        seekSlider_ = new QSlider(Qt::Horizontal);
        seekSlider_->setRange(0, 0);
        timeline->addWidget(elapsedLabel_);
        timeline->addWidget(seekSlider_, 1);
        timeline->addWidget(durationLabel_);
        layout->addLayout(timeline);

        auto *transport = new QHBoxLayout;
        transport->setSpacing(8);
        shuffleButton_ = makeButton("SHUFFLE", "toggle");
        shuffleButton_->setCheckable(true);
        auto *previous = makeButton("Ⅱ◀");
        playButton_ = makeButton("▶  PLAY", "play");
        auto *next = makeButton("▶Ⅱ");
        repeatButton_ = makeButton("REPEAT", "toggle");
        repeatButton_->setCheckable(true);
        transport->addWidget(shuffleButton_);
        transport->addStretch();
        transport->addWidget(previous);
        transport->addWidget(playButton_);
        transport->addWidget(next);
        transport->addStretch();
        transport->addWidget(repeatButton_);
        layout->addLayout(transport);

        auto *queueHeader = new QHBoxLayout;
        auto *queueTitle = new QLabel("PLAY QUEUE");
        queueTitle->setObjectName("section");
        countLabel_ = new QLabel("0 TRACKS");
        countLabel_->setObjectName("section");
        queueHeader->addWidget(queueTitle);
        queueHeader->addStretch();
        queueHeader->addWidget(countLabel_);
        layout->addLayout(queueHeader);

        queue_ = new QListWidget;
        queue_->setAlternatingRowColors(true);
        queue_->setSelectionMode(QListWidget::SingleSelection);
        queue_->setDragDropMode(QListWidget::InternalMove);
        layout->addWidget(queue_, 1);

        auto *footer = new QHBoxLayout;
        auto *add = makeButton("+  ADD TRACKS");
        auto *remove = makeButton("REMOVE");
        auto *clear = makeButton("CLEAR QUEUE");
        auto *volumeTitle = new QLabel("VOL");
        volumeTitle->setObjectName("section");
        volumeSlider_ = new QSlider(Qt::Horizontal);
        volumeSlider_->setRange(0, 100);
        volumeSlider_->setValue(72);
        volumeSlider_->setFixedWidth(90);
        footer->addWidget(add);
        footer->addWidget(remove);
        footer->addWidget(clear);
        footer->addStretch();
        footer->addWidget(volumeTitle);
        footer->addWidget(volumeSlider_);
        layout->addLayout(footer);

        setCentralWidget(shell);

        connect(add, &QPushButton::clicked, this, [this] { openFiles(); });
        connect(remove, &QPushButton::clicked, this, [this] { removeSelected(); });
        connect(clear, &QPushButton::clicked, this, [this] { clearQueue(); });
        connect(playButton_, &QPushButton::clicked, this, [this] { togglePlayback(); });
        connect(previous, &QPushButton::clicked, this, [this] { playRelative(-1); });
        connect(next, &QPushButton::clicked, this, [this] { playRelative(1); });
        connect(queue_, &QListWidget::itemDoubleClicked, this, [this](QListWidgetItem *item) {
            playIndex(queue_->row(item));
        });
        connect(queue_->model(), &QAbstractItemModel::rowsMoved, this,
                [this](const QModelIndex &, int start, int end, const QModelIndex &, int destination) {
                    if (start != end)
                        return;
                    const int target = destination > start ? destination - 1 : destination;
                    if (target == start || target < 0 || target >= tracks_.size())
                        return;
                    if (currentIndex_ == start)
                        currentIndex_ = target;
                    else if (start < currentIndex_ && currentIndex_ <= target)
                        --currentIndex_;
                    else if (target <= currentIndex_ && currentIndex_ < start)
                        ++currentIndex_;
                    tracks_.move(start, target);
                });
        connect(player_, &QMediaPlayer::positionChanged, this, [this](qint64 position) {
            if (!seekSlider_->isSliderDown())
                seekSlider_->setValue(static_cast<int>(position));
            elapsedLabel_->setText(formatTime(position));
        });
        connect(player_, &QMediaPlayer::durationChanged, this, [this](qint64 duration) {
            seekSlider_->setRange(0, static_cast<int>(duration));
            durationLabel_->setText(formatTime(duration));
        });
        connect(seekSlider_, &QSlider::sliderMoved, this, [this](int position) {
            elapsedLabel_->setText(formatTime(position));
        });
        connect(seekSlider_, &QSlider::sliderReleased, this, [this] {
            player_->setPosition(seekSlider_->value());
        });
        connect(volumeSlider_, &QSlider::valueChanged, this, [this](int value) {
            audio_->setVolume(value / 100.0);
        });
        connect(player_, &QMediaPlayer::playbackStateChanged, this, [this](QMediaPlayer::PlaybackState state) {
            const bool playing = state == QMediaPlayer::PlayingState;
            playButton_->setText(playing ? "❚❚  PAUSE" : "▶  PLAY");
        });
        connect(player_, &QMediaPlayer::mediaStatusChanged, this, [this](QMediaPlayer::MediaStatus status) {
            if (status != QMediaPlayer::EndOfMedia)
                return;
            if (repeatButton_->isChecked())
                playIndex(currentIndex_);
            else
                playRelative(1);
        });
        connect(player_, &QMediaPlayer::errorOccurred, this,
                [this](QMediaPlayer::Error, const QString &message) {
                    artistLabel_->setText(QString("PLAYBACK ERROR  /  %1").arg(message));
                });

        new QShortcut(QKeySequence(Qt::Key_Space), this, [this] { togglePlayback(); });
        new QShortcut(QKeySequence(Qt::Key_Right), this, [this] { player_->setPosition(player_->position() + 5000); });
        new QShortcut(QKeySequence(Qt::Key_Left), this, [this] { player_->setPosition(player_->position() - 5000); });
    }

protected:
    void dragEnterEvent(QDragEnterEvent *event) override {
        if (event->mimeData()->hasUrls())
            event->acceptProposedAction();
    }

    void dropEvent(QDropEvent *event) override {
        addFiles(event->mimeData()->urls());
        event->acceptProposedAction();
    }

private:
    QPushButton *makeButton(const QString &text, const QString &name = {}) {
        auto *button = new QPushButton(text);
        if (!name.isEmpty())
            button->setObjectName(name);
        return button;
    }

    static QString formatTime(qint64 milliseconds) {
        const auto seconds = static_cast<int>(milliseconds / 1000);
        return QTime(0, 0).addSecs(seconds).toString(seconds >= 3600 ? "h:mm:ss" : "mm:ss");
    }

    void openFiles() {
        const auto paths = QFileDialog::getOpenFileNames(
            this, "Add audio tracks", {},
            "Audio files (*.mp3 *.wav *.ogg *.flac *.m4a *.aac *.wma);;All files (*)");
        QList<QUrl> urls;
        for (const auto &path : paths)
            urls.append(QUrl::fromLocalFile(path));
        addFiles(urls);
    }

    void addFiles(const QList<QUrl> &urls) {
        for (const auto &url : urls) {
            if (!url.isLocalFile())
                continue;
            const QFileInfo file(url.toLocalFile());
            if (!file.exists() || !file.isFile())
                continue;
            tracks_.append(url);
            auto *item = new QListWidgetItem(
                QString("%1     ·     %2").arg(file.completeBaseName(), file.suffix().toUpper()), queue_);
            item->setToolTip(file.absoluteFilePath());
        }
        updateCount();
        if (currentIndex_ < 0 && !tracks_.isEmpty())
            playIndex(0);
    }

    void playIndex(int index) {
        if (index < 0 || index >= tracks_.size())
            return;
        currentIndex_ = index;
        queue_->setCurrentRow(index);
        const QFileInfo file(tracks_.at(index).toLocalFile());
        trackLabel_->setText(file.completeBaseName());
        artistLabel_->setText(QString("LOCAL FILE  /  %1").arg(file.suffix().toUpper()));
        player_->setSource(tracks_.at(index));
        player_->play();
    }

    void togglePlayback() {
        if (player_->playbackState() == QMediaPlayer::PlayingState) {
            player_->pause();
        } else if (currentIndex_ >= 0) {
            player_->play();
        } else if (!tracks_.isEmpty()) {
            playIndex(0);
        }
    }

    void playRelative(int direction) {
        if (tracks_.isEmpty())
            return;
        int nextIndex = currentIndex_ + direction;
        if (shuffleButton_->isChecked() && tracks_.size() > 1) {
            do {
                nextIndex = QRandomGenerator::global()->bounded(static_cast<int>(tracks_.size()));
            } while (nextIndex == currentIndex_);
        } else if (repeatButton_->isChecked()) {
            nextIndex = (nextIndex + tracks_.size()) % tracks_.size();
        } else if (nextIndex < 0 || nextIndex >= tracks_.size()) {
            player_->stop();
            return;
        }
        playIndex(nextIndex);
    }

    void removeSelected() {
        const int row = queue_->currentRow();
        if (row < 0 || row >= tracks_.size())
            return;
        const bool removingCurrent = row == currentIndex_;
        if (row < currentIndex_)
            --currentIndex_;
        tracks_.removeAt(row);
        delete queue_->takeItem(row);
        if (tracks_.isEmpty()) {
            player_->stop();
            currentIndex_ = -1;
            trackLabel_->setText("Nothing in the queue");
            artistLabel_->setText("Add some music to get started");
        } else if (removingCurrent) {
            currentIndex_ = -1;
            playIndex(qMin(row, tracks_.size() - 1));
        }
        updateCount();
    }

    void clearQueue() {
        player_->stop();
        tracks_.clear();
        queue_->clear();
        currentIndex_ = -1;
        trackLabel_->setText("Nothing in the queue");
        artistLabel_->setText("Add some music to get started");
        seekSlider_->setRange(0, 0);
        elapsedLabel_->setText("00:00");
        durationLabel_->setText("00:00");
        updateCount();
    }

    void updateCount() {
        countLabel_->setText(QString("%1 TRACK%2").arg(tracks_.size()).arg(tracks_.size() == 1 ? "" : "S"));
    }

    QMediaPlayer *player_ = nullptr;
    QAudioOutput *audio_ = nullptr;
    QListWidget *queue_ = nullptr;
    QLabel *trackLabel_ = nullptr;
    QLabel *artistLabel_ = nullptr;
    QLabel *elapsedLabel_ = nullptr;
    QLabel *durationLabel_ = nullptr;
    QLabel *countLabel_ = nullptr;
    QSlider *seekSlider_ = nullptr;
    QSlider *volumeSlider_ = nullptr;
    QPushButton *playButton_ = nullptr;
    QPushButton *shuffleButton_ = nullptr;
    QPushButton *repeatButton_ = nullptr;
    QList<QUrl> tracks_;
    int currentIndex_ = -1;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    FinalReverbPlayer player;
    player.show();
    return app.exec();
}
