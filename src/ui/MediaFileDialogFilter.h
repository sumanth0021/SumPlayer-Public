#pragma once

#include <QString>

namespace SameknPlayer
{

inline QString mediaFileDialogFilter()
{
    return QStringLiteral(
        "Media Files (*.mp4 *.m4v *.mkv *.mov *.avi *.webm *.mpg *.mpeg *.m2v "
        "*.ts *.mts *.m2ts *.flv *.ogv *.ogg *.wmv *.asf *.mp3 *.m4a *.aac "
        "*.ac3 *.eac3 *.flac *.opus *.oga *.wav *.wma);;All Files (*.*)");
}

}
