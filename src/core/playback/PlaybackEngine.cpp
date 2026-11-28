#include "core/playback/PlaybackEngine.h"

#include <ass/ass.h>

#include <algorithm>
<<<<<<< HEAD
#include <chrono>
=======
#include <cerrno>
#include <cctype>
#include <climits>
#include <chrono>
#include <cmath>
>>>>>>> private/main
#include <cstring>
#include <fstream>
#include <iostream>
#include <thread>
#include <vector>

extern "C"
{
    #include <libavformat/avformat.h>
    #include <libavcodec/avcodec.h>
    #include <libavutil/avutil.h>
    #include <libavutil/imgutils.h>
    #include <libavutil/opt.h>
<<<<<<< HEAD
=======
#include <libavutil/display.h>
>>>>>>> private/main
    #include <libswscale/swscale.h>
    #include <libswresample/swresample.h>
    #include <libavutil/hwcontext.h>
    typedef struct ass_library ASS_Library;
    typedef struct ass_renderer ASS_Renderer;
    typedef struct ass_track ASS_Track;
}

namespace SumPlayer
{

<<<<<<< HEAD
=======
static void initializePlainTextAssTrack(ASS_Track* track)
{
    static const char header[] =
        "[Script Info]\n"
        "ScriptType: v4.00+\n"
        "PlayResX: 1920\n"
        "PlayResY: 1080\n"
        "[V4+ Styles]\n"
        "Format: Name, Fontname, Fontsize, PrimaryColour, SecondaryColour, OutlineColour, BackColour, Bold, Italic, Underline, StrikeOut, ScaleX, ScaleY, Spacing, Angle, BorderStyle, Outline, Shadow, Alignment, MarginL, MarginR, MarginV, Encoding\n"
        "Style: Default,Arial,48,&H00FFFFFF,&H000000FF,&H00000000,&H80000000,0,0,0,0,100,100,0,0,1,2,1,2,30,30,40,1\n"
        "[Events]\n"
        "Format: Layer, Start, End, Style, Name, MarginL, MarginR, MarginV, Effect, Text\n";
    if (track)
        ass_process_data(track, const_cast<char*>(header), (int)sizeof(header) - 1);
}

static int swscaleColorspaceFor(AVColorSpace colorspace)
{
    switch (colorspace)
    {
        case AVCOL_SPC_BT709: return SWS_CS_ITU709;
        case AVCOL_SPC_FCC: return SWS_CS_FCC;
        case AVCOL_SPC_SMPTE240M: return SWS_CS_SMPTE240M;
        case AVCOL_SPC_BT2020_NCL:
        case AVCOL_SPC_BT2020_CL: return SWS_CS_BT2020;
        case AVCOL_SPC_BT470BG:
        case AVCOL_SPC_SMPTE170M:
        case AVCOL_SPC_UNSPECIFIED:
        default: return SWS_CS_ITU601;
    }
}

static ASS_Track* loadTextSubtitleTrack(
    ASS_Library* library, const std::string& filepath, std::string& error)
{
    AVFormatContext* format = nullptr;
    AVCodecContext* decoderContext = nullptr;
    AVPacket* packet = nullptr;
    ASS_Track* track = nullptr;
    auto cleanup = [&]()
    {
        if (packet) av_packet_free(&packet);
        if (decoderContext) avcodec_free_context(&decoderContext);
        if (format) avformat_close_input(&format);
    };
    auto fail = [&](const std::string& message) -> ASS_Track*
    {
        error = message;
        cleanup();
        if (track) ass_free_track(track);
        return nullptr;
    };

    int result = avformat_open_input(&format, filepath.c_str(), nullptr, nullptr);
    if (result >= 0) result = avformat_find_stream_info(format, nullptr);
    if (result < 0) return fail("FFmpeg could not read the subtitle file.");

    const int streamIndex = av_find_best_stream(
        format, AVMEDIA_TYPE_SUBTITLE, -1, -1, nullptr, 0);
    if (streamIndex < 0)
        return fail("No supported subtitle stream was found in the file.");

    AVStream* stream = format->streams[streamIndex];
    const AVCodec* codec = avcodec_find_decoder(stream->codecpar->codec_id);
    if (!codec) return fail("No decoder is available for this subtitle format.");

    decoderContext = avcodec_alloc_context3(codec);
    if (!decoderContext) return fail("Could not allocate the subtitle decoder.");
    result = avcodec_parameters_to_context(decoderContext, stream->codecpar);
    if (result >= 0) result = avcodec_open2(decoderContext, codec, nullptr);
    if (result < 0) return fail("Could not open the subtitle decoder.");

    track = ass_new_track(library);
    if (!track) return fail("Could not allocate a subtitle track.");
    initializePlainTextAssTrack(track);

    packet = av_packet_alloc();
    if (!packet) return fail("Could not allocate a subtitle packet.");

    int readOrder = 1000000;
    int cueCount = 0;
    while (av_read_frame(format, packet) >= 0)
    {
        if (packet->stream_index == streamIndex)
        {
            AVSubtitle subtitle{};
            int gotSubtitle = 0;
            const int decodeResult = avcodec_decode_subtitle2(
                decoderContext, &subtitle, &gotSubtitle, packet);
            if (decodeResult >= 0 && gotSubtitle)
            {
                int64_t packetTimestamp = packet->pts;
                if (packetTimestamp == AV_NOPTS_VALUE) packetTimestamp = packet->dts;
                const double packetTime = packetTimestamp == AV_NOPTS_VALUE
                    ? 0.0 : packetTimestamp * av_q2d(stream->time_base);
                const long long startMs = (long long)(packetTime * 1000.0)
                    + subtitle.start_display_time;
                long long durationMs = subtitle.end_display_time - subtitle.start_display_time;
                if (durationMs <= 0 && packet->duration > 0)
                    durationMs = (long long)(packet->duration
                        * av_q2d(stream->time_base) * 1000.0);
                if (durationMs <= 0) durationMs = 3000;

                for (unsigned int i = 0; i < subtitle.num_rects; ++i)
                {
                    AVSubtitleRect* rect = subtitle.rects[i];
                    if (rect->type == SUBTITLE_ASS && rect->ass)
                    {
                        ass_process_chunk(track, rect->ass, (int)strlen(rect->ass),
                                          startMs, durationMs);
                        ++cueCount;
                    }
                    else if (rect->type == SUBTITLE_TEXT && rect->text)
                    {
                        std::string text(rect->text);
                        for (size_t pos = 0;
                             (pos = text.find('\n', pos)) != std::string::npos; )
                        {
                            text.replace(pos, 1, "\\N");
                            pos += 2;
                        }
                        text.erase(std::remove(text.begin(), text.end(), '\r'), text.end());
                        const std::string chunk = std::to_string(readOrder++)
                            + ",0,Default,,0,0,0,," + text;
                        ass_process_chunk(track, chunk.data(), (int)chunk.size(),
                                          startMs, durationMs);
                        ++cueCount;
                    }
                }
            }
            avsubtitle_free(&subtitle);
        }
        av_packet_unref(packet);
    }

    cleanup();
    if (cueCount == 0)
        return fail("No text subtitle cues could be decoded from this file.");
    return track;
}

>>>>>>> private/main
PlaybackEngine::PlaybackEngine()
    : m_formatCtx(nullptr)
    , m_videoCodecCtx(nullptr)
    , m_audioCodecCtx(nullptr)
    , m_videoFrame(nullptr)
    , m_audioFrame(nullptr)
<<<<<<< HEAD
    , m_videoFrameRGB(nullptr)
=======
>>>>>>> private/main
    , m_swsCtx(nullptr)
    , m_swrCtx(nullptr)
    , m_videoStreamIndex(-1)
    , m_audioStreamIndex(-1)
    , m_width(0)
    , m_height(0)
<<<<<<< HEAD
    , m_frameRate(0.0)
    , m_duration(0.0)
    , m_sampleRate(44100)
    , m_channels(2)
    , m_rgbBuffer(nullptr)
    , m_videoQueue(48)
=======
    , m_videoOutputWidth(1920)
    , m_videoOutputHeight(1080)
    , m_assFrameWidth(0)
    , m_assFrameHeight(0)
    , m_frameRate(0.0)
    , m_displayRotationDegrees(0.0)
    , m_duration(0.0)
    , m_mediaStartTime(0.0)
    , m_sampleRate(44100)
    , m_channels(2)
    // RGB frames are large (about 24 MiB each at 4K). Keep this queue short
    // so decoding cannot buffer close to a gigabyte of uncompressed video.
    , m_videoQueue(4)
>>>>>>> private/main
    , m_audioQueue(120)
    , m_running(false)
    , m_isOpen(false)
    , m_startPts(-1.0)
    , m_paused(false)
    , m_seekRequested(false)
    , m_seekTarget(0.0)
    , m_swFrame(nullptr)
    , m_hwDeviceCtx(nullptr)
<<<<<<< HEAD
    , m_hwDecodeActive(false)
=======
    , m_videoDecodeMode(VideoDecodeMode::Unknown)
    , m_videoFallbackPending(false)
    , m_decodedVideoFrameCount(0)
    , m_renderedVideoFrameCount(0)
    , m_lastDecodedVideoFrameMs(0)
>>>>>>> private/main
    , m_audioTrackChangeRequest(false)
    , m_audioTrackChangeTarget(-1)
    , m_audioSwitchPending(false)
    , m_pendingAudioStreamIndex(-1)
    , m_pendingAudioCodecCtx(nullptr)
    , m_pendingSwrCtx(nullptr)
    , m_pendingAudioFrame(nullptr)
    , m_subtitleStreamIndex(-1)
<<<<<<< HEAD
=======
    , m_plainTextSubtitleReadOrder(1000000)
>>>>>>> private/main
    , m_subtitleCodecCtx(nullptr)
    , m_assLibrary(nullptr)
    , m_assRenderer(nullptr)
    , m_assTrack(nullptr)
    , m_subtitleTrackChangeRequest(false)
    , m_subtitleTrackChangeTarget(-2) 
    , m_subtitleFileLoadRequested(false)
    , m_loopEnabled(false)

{
    initSubtitleSystem();
}

PlaybackEngine::~PlaybackEngine()
{
    stop();
    if (m_assRenderer) ass_renderer_done(m_assRenderer);
    if (m_assLibrary)  ass_library_done(m_assLibrary);
}

bool PlaybackEngine::open(const std::string& filepath)
{
    stop();

    int result = avformat_open_input(
        &m_formatCtx, filepath.c_str(), nullptr, nullptr);
        
    if (result < 0)
    {
        char errBuf[256];
        av_strerror(result, errBuf, sizeof(errBuf));
        reportError(ErrorSeverity::Error, std::string("Cannot open file: ") + errBuf);
        return false;
    }

<<<<<<< HEAD
    avformat_find_stream_info(m_formatCtx, nullptr);
=======
    int streamInfoResult = avformat_find_stream_info(m_formatCtx, nullptr);
    if (streamInfoResult < 0)
    {
        char errBuf[AV_ERROR_MAX_STRING_SIZE] = {};
        av_strerror(streamInfoResult, errBuf, sizeof(errBuf));
        reportError(ErrorSeverity::Error,
            std::string("Could not read media stream information: ") + errBuf);
        stop();
        return false;
    }
>>>>>>> private/main

    m_videoStreamIndex = av_find_best_stream(
        m_formatCtx, AVMEDIA_TYPE_VIDEO, -1, -1, nullptr, 0);

    m_audioStreamIndex = av_find_best_stream(
        m_formatCtx, AVMEDIA_TYPE_AUDIO, -1, -1, nullptr, 0);

    m_subtitleStreamIndex = av_find_best_stream(
    m_formatCtx, AVMEDIA_TYPE_SUBTITLE, -1, -1, nullptr, 0);

<<<<<<< HEAD
    if (m_videoStreamIndex < 0)
    {
        reportError(ErrorSeverity::Error, "This file has no video stream.");
=======
    if (m_videoStreamIndex < 0 && m_audioStreamIndex < 0)
    {
        reportError(ErrorSeverity::Error, "This file has no playable audio or video stream.");
        stop();
>>>>>>> private/main
        return false;
    }

    if (m_subtitleStreamIndex >= 0) openSubtitleCodec();

<<<<<<< HEAD
    if (m_formatCtx->duration != AV_NOPTS_VALUE)
        m_duration = (double)m_formatCtx->duration / AV_TIME_BASE;

    AVStream* vStream = m_formatCtx->streams[m_videoStreamIndex];
    if (vStream->avg_frame_rate.den != 0)
        m_frameRate = (double)vStream->avg_frame_rate.num
                    / (double)vStream->avg_frame_rate.den;

    if (!openVideoCodec()) { stop(); return false; }
    if (m_audioStreamIndex >= 0) openAudioCodec();
=======
    m_duration = 0.0;
    m_mediaStartTime = m_formatCtx->start_time == AV_NOPTS_VALUE
        ? 0.0 : (double)m_formatCtx->start_time / AV_TIME_BASE;
    if (m_formatCtx->duration != AV_NOPTS_VALUE)
        m_duration = (double)m_formatCtx->duration / AV_TIME_BASE;

    m_frameRate = 0.0;
    if (m_videoStreamIndex >= 0)
    {
        AVStream* vStream = m_formatCtx->streams[m_videoStreamIndex];
        if (vStream->avg_frame_rate.den != 0)
            m_frameRate = (double)vStream->avg_frame_rate.num
                        / (double)vStream->avg_frame_rate.den;
        if (!openVideoCodec()) { stop(); return false; }
    }
    else
    {
        m_width = 0;
        m_height = 0;
        m_videoDecodeMode.store(VideoDecodeMode::Unknown);
    }
    if (m_audioStreamIndex >= 0) openAudioCodec();
    if (!m_videoCodecCtx && !m_audioCodecCtx)
    {
        reportError(ErrorSeverity::Error, "No audio or video stream could be decoded.");
        stop();
        return false;
    }
>>>>>>> private/main

    m_videoFrame    = av_frame_alloc();
    m_swFrame = av_frame_alloc();
    m_audioFrame    = av_frame_alloc();
<<<<<<< HEAD
    m_videoFrameRGB = av_frame_alloc();

    int bufSize = av_image_get_buffer_size(
        AV_PIX_FMT_RGB24, m_width, m_height, 1);
    m_rgbBuffer = (uint8_t*)av_malloc(bufSize);

    av_image_fill_arrays(
        m_videoFrameRGB->data,
        m_videoFrameRGB->linesize,
        m_rgbBuffer,
        AV_PIX_FMT_RGB24,
        m_width, m_height, 1
    );

=======
>>>>>>> private/main
    m_isOpen.store(true);
    std::cout << "[PlaybackEngine] Opened: " << filepath << std::endl;
    std::cout << "[PlaybackEngine] "
              << m_width << "x" << m_height
              << " @ " << m_frameRate << "fps" << std::endl;

    return true;
}

bool PlaybackEngine::initSubtitleSystem()
{
    m_assLibrary = ass_library_init();
    if (!m_assLibrary)
    {
        std::cout << "[PlaybackEngine] Failed to init ASS library." << std::endl;
        return false;
    }

    ass_set_message_cb(m_assLibrary,
        [](int level, const char* fmt, va_list args, void* data)
        {
            char buf[512];
            vsnprintf(buf, sizeof(buf), fmt, args);
            std::cout << "[libass level " << level << "] " << buf << std::endl;
        },
        nullptr);

    m_assRenderer = ass_renderer_init(m_assLibrary);
    if (!m_assRenderer)
    {
        std::cout << "[PlaybackEngine] Failed to init ASS renderer." << std::endl;
        return false;
    }

    ass_set_fonts(m_assRenderer, nullptr, "sans-serif",
                  ASS_FONTPROVIDER_AUTODETECT, nullptr, 1);

    std::cout << "[PlaybackEngine] Subtitle system initialized." << std::endl;
    return true;
}

bool PlaybackEngine::openSubtitleCodec()
{
    AVStream* stream = m_formatCtx->streams[m_subtitleStreamIndex];
    AVCodecParameters* params = stream->codecpar;
    const AVCodec* codec = avcodec_find_decoder(params->codec_id);
    if (!codec) 
    {
        reportError(ErrorSeverity::Warning, "This subtitle format is not supported.");
        return false;
    }

    m_subtitleCodecCtx = avcodec_alloc_context3(codec);
    if (!m_subtitleCodecCtx) return false;

    avcodec_parameters_to_context(m_subtitleCodecCtx, params);

    if (avcodec_open2(m_subtitleCodecCtx, codec, nullptr) < 0)
    {
        reportError(ErrorSeverity::Warning, "Failed to open the subtitle track.");
        return false;
    }

    m_assTrack = ass_new_track(m_assLibrary);
<<<<<<< HEAD
=======
    m_plainTextSubtitleReadOrder = 1000000;
>>>>>>> private/main

    if (m_subtitleCodecCtx->subtitle_header && m_subtitleCodecCtx->subtitle_header_size > 0)
    {
        ass_process_codec_private(m_assTrack,
            (char*)m_subtitleCodecCtx->subtitle_header,
            m_subtitleCodecCtx->subtitle_header_size);
    }
    else if (params->extradata && params->extradata_size > 0)
    {
<<<<<<< HEAD
        
        ass_process_codec_private(m_assTrack,
            (char*)params->extradata, params->extradata_size);
    }
=======
        ass_process_codec_private(m_assTrack,
            (char*)params->extradata, params->extradata_size);
    }
    else
    {
        // Plain text subtitle codecs have no ASS header. Give libass a default
        // event format and readable style so their decoded text cues can render.
        initializePlainTextAssTrack(m_assTrack);
    }
>>>>>>> private/main

    std::cout << "[PlaybackEngine] Subtitle codec opened: " << codec->name << std::endl;
    return true;
}

void PlaybackEngine::decodeSubtitlePacket(AVPacket* packet)
{
    if (!m_subtitleCodecCtx || !packet) return;

    AVSubtitle subtitle;
    int gotSubtitle = 0;

    int result = avcodec_decode_subtitle2(
        m_subtitleCodecCtx, &subtitle, &gotSubtitle, packet);

    if (result < 0 || !gotSubtitle) return;

    AVStream* stream = m_formatCtx->streams[m_subtitleStreamIndex];
    double packetTime = 0.0;
    if (packet->pts != AV_NOPTS_VALUE)
        packetTime = (double)packet->pts * av_q2d(stream->time_base);

    if (subtitle.num_rects == 0)
    {
        std::lock_guard<std::mutex> lock(m_subtitleMutex);
        if (!m_bitmapSubtitles.empty())
        {
            m_bitmapSubtitles.back().endTime = packetTime;
        }
        avsubtitle_free(&subtitle);
        return;
    }

    for (unsigned int i = 0; i < subtitle.num_rects; i++)
    {
        AVSubtitleRect* rect = subtitle.rects[i];

        if (rect->type == SUBTITLE_ASS && rect->ass && m_assTrack)
        {
            long long startMs = (long long)((packetTime * 1000.0)
                + subtitle.start_display_time);

            long long durationMs = subtitle.end_display_time - subtitle.start_display_time;

            if (durationMs <= 0 && packet->duration > 0)
            {
                durationMs = (long long)(packet->duration * av_q2d(stream->time_base) * 1000.0);
            }

            if (durationMs <= 0) durationMs = 3000;

            std::lock_guard<std::mutex> lock(m_subtitleMutex);
            ass_process_chunk(m_assTrack, rect->ass,
                (int)strlen(rect->ass), startMs, durationMs);
        }
<<<<<<< HEAD
=======
        else if (rect->type == SUBTITLE_TEXT && rect->text && m_assTrack)
        {
            long long startMs = (long long)((packetTime * 1000.0)
                + subtitle.start_display_time);
            long long durationMs = subtitle.end_display_time - subtitle.start_display_time;
            if (durationMs <= 0 && packet->duration > 0)
                durationMs = (long long)(packet->duration * av_q2d(stream->time_base) * 1000.0);
            if (durationMs <= 0) durationMs = 3000;

            std::string text(rect->text);
            for (size_t pos = 0; (pos = text.find('\n', pos)) != std::string::npos; )
            {
                text.replace(pos, 1, "\\N");
                pos += 2;
            }
            text.erase(std::remove(text.begin(), text.end(), '\r'), text.end());

            // ass_process_chunk expects Matroska's event payload (without the
            // ASS "Dialogue:" prefix or explicit timestamps).
            const std::string chunk = std::to_string(m_plainTextSubtitleReadOrder++) +
                ",0,Default,,0,0,0,," + text;
            std::lock_guard<std::mutex> lock(m_subtitleMutex);
            ass_process_chunk(m_assTrack, chunk.data(), (int)chunk.size(),
                              startMs, durationMs);
        }
>>>>>>> private/main
        else if (rect->type == SUBTITLE_BITMAP && rect->data[0] && rect->data[1])
        {
            BitmapSubtitle bs;
            bs.w = rect->w;
            bs.h = rect->h;
            bs.x = rect->x;
            bs.y = rect->y;
            bs.rgba.resize((size_t)rect->w * rect->h * 4);

            const uint8_t* indices = rect->data[0];
            const uint32_t* palette = (const uint32_t*)rect->data[1];

            for (int y = 0; y < rect->h; y++)
            {
                for (int x = 0; x < rect->w; x++)
                {
                    uint8_t idx = indices[y * rect->linesize[0] + x];
                    uint32_t argb = palette[idx];

                    uint8_t a = (argb >> 24) & 0xFF;
                    uint8_t r = (argb >> 16) & 0xFF;
                    uint8_t g = (argb >> 8)  & 0xFF;
                    uint8_t b = argb & 0xFF;

                    size_t off = ((size_t)y * rect->w + x) * 4;
                    bs.rgba[off + 0] = r;
                    bs.rgba[off + 1] = g;
                    bs.rgba[off + 2] = b;
                    bs.rgba[off + 3] = a;
                }
            }

            double durationSeconds = 2.0;
            if (packet->duration > 0)
            {
                durationSeconds = (double)packet->duration * av_q2d(stream->time_base);
            }

            bs.startTime = packetTime;
            bs.endTime   = packetTime + durationSeconds;
            bs.active    = true;

            std::lock_guard<std::mutex> lock(m_subtitleMutex);
            m_bitmapSubtitles.push_back(std::move(bs));

            while (m_bitmapSubtitles.size() > 8)
                m_bitmapSubtitles.pop_front();

            std::cout << "[PlaybackEngine] Bitmap subtitle queued: " << rect->w << "x" << rect->h
                       << " showing " << bs.startTime << "s - " << bs.endTime << "s"
                       << " (queue size " << m_bitmapSubtitles.size() << ")" << std::endl;
        }
    }

    avsubtitle_free(&subtitle);
}

void PlaybackEngine::compositeSubtitles(uint8_t* rgbData, int linesize, int width, int height, double videoPts)
{
    if (!m_assRenderer || !m_assTrack) return;

    std::lock_guard<std::mutex> lock(m_subtitleMutex);

<<<<<<< HEAD
    long long timestampMs = (long long)(videoPts * 1000.0);
=======
    if (m_assFrameWidth != width || m_assFrameHeight != height)
    {
        ass_set_frame_size(m_assRenderer, width, height);
        ass_set_storage_size(m_assRenderer, width, height);
        m_assFrameWidth = width;
        m_assFrameHeight = height;
    }

    // Render at an adjusted media timestamp. A positive user delay therefore
    // makes a cue appear later on the video timeline.
    const double subtitlePts = videoPts - m_subtitleDelaySeconds.load();
    const int verticalOffsetPixels = (int)std::lround(
        m_subtitleVerticalOffset.load() * height);
    long long timestampMs = (long long)(subtitlePts * 1000.0);
>>>>>>> private/main
    int changeDetected = 0;

    ASS_Image* img = ass_render_frame(
        m_assRenderer, m_assTrack, timestampMs, &changeDetected);

    static double lastPtsWithSub = -1.0;
    bool hasImage = (img != nullptr);
    if (hasImage && lastPtsWithSub < 0.0)
        std::cout << "[SubDebug] TEXT subtitle appeared at pts=" << videoPts << std::endl;
    if (!hasImage && lastPtsWithSub >= 0.0)
        std::cout << "[SubDebug] TEXT subtitle disappeared at pts=" << videoPts << std::endl;
    lastPtsWithSub = hasImage ? videoPts : -1.0;

    for (; img != nullptr; img = img->next)
    {
        uint8_t r = (img->color >> 24) & 0xFF;
        uint8_t g = (img->color >> 16) & 0xFF;
        uint8_t b = (img->color >> 8)  & 0xFF;
        uint8_t alphaBase = 255 - (img->color & 0xFF);

        const uint8_t* bitmap = img->bitmap;

        for (int y = 0; y < img->h; y++)
        {
<<<<<<< HEAD
            int destY = img->dst_y + y;
=======
            int destY = img->dst_y + y - verticalOffsetPixels;
>>>>>>> private/main
            if (destY < 0 || destY >= height) continue;

            for (int x = 0; x < img->w; x++)
            {
                int destX = img->dst_x + x;
                if (destX < 0 || destX >= width) continue;

                uint8_t glyphAlpha = bitmap[y * img->stride + x];
                if (glyphAlpha == 0) continue;

                float a = (glyphAlpha / 255.0f) * (alphaBase / 255.0f);

                int pixelOffset = destY * linesize + destX * 3;
                uint8_t* dst = rgbData + pixelOffset;

                dst[0] = (uint8_t)(r * a + dst[0] * (1.0f - a));
                dst[1] = (uint8_t)(g * a + dst[1] * (1.0f - a));
                dst[2] = (uint8_t)(b * a + dst[2] * (1.0f - a));
            }
        }
    }
}

void PlaybackEngine::compositeBitmapSubtitle(uint8_t* rgbData, int linesize, int width, int height, double videoPts)
{
    std::lock_guard<std::mutex> lock(m_subtitleMutex);

<<<<<<< HEAD
    while (!m_bitmapSubtitles.empty() && videoPts > m_bitmapSubtitles.front().endTime)
        m_bitmapSubtitles.pop_front();

    for (const BitmapSubtitle& bs : m_bitmapSubtitles)
    {
        if (videoPts < bs.startTime || videoPts > bs.endTime) continue;

        for (int y = 0; y < bs.h; y++)
        {
            int destY = bs.y + y;
            if (destY < 0 || destY >= height) continue;

            for (int x = 0; x < bs.w; x++)
            {
                int destX = bs.x + x;
                if (destX < 0 || destX >= width) continue;

                size_t off = ((size_t)y * bs.w + x) * 4;
=======
    const double subtitlePts = videoPts - m_subtitleDelaySeconds.load();
    const double subtitleScale = m_subtitleFontScale.load();
    const int verticalOffsetPixels = (int)std::lround(
        m_subtitleVerticalOffset.load() * height);

    while (!m_bitmapSubtitles.empty() && subtitlePts > m_bitmapSubtitles.front().endTime)
        m_bitmapSubtitles.pop_front();

    const double scaleX = (m_width > 0 ? (double)width / m_width : 1.0) * subtitleScale;
    const double scaleY = (m_height > 0 ? (double)height / m_height : 1.0) * subtitleScale;
    for (const BitmapSubtitle& bs : m_bitmapSubtitles)
    {
        if (subtitlePts < bs.startTime || subtitlePts > bs.endTime) continue;

        const int scaledWidth = std::max(1, (int)std::lround(bs.w * scaleX));
        const int scaledHeight = std::max(1, (int)std::lround(bs.h * scaleY));
        const double baseScaleX = m_width > 0 ? (double)width / m_width : 1.0;
        const double baseScaleY = m_height > 0 ? (double)height / m_height : 1.0;
        const int baseWidth = std::max(1, (int)std::lround(bs.w * baseScaleX));
        const int baseHeight = std::max(1, (int)std::lround(bs.h * baseScaleY));
        const int originX = (int)std::lround(bs.x * baseScaleX)
            - (scaledWidth - baseWidth) / 2;
        // Keep the original bottom edge when changing size, then apply the
        // user's vertical positioning adjustment.
        const int originY = (int)std::lround(bs.y * baseScaleY) + baseHeight
            - scaledHeight - verticalOffsetPixels;
        for (int y = 0; y < scaledHeight; y++)
        {
            int sourceY = std::min(bs.h - 1, (int)(y / scaleY));
            int destY = originY + y;
            if (destY < 0 || destY >= height) continue;

            for (int x = 0; x < scaledWidth; x++)
            {
                int sourceX = std::min(bs.w - 1, (int)(x / scaleX));
                int destX = originX + x;
                if (destX < 0 || destX >= width) continue;

                size_t off = ((size_t)sourceY * bs.w + sourceX) * 4;
>>>>>>> private/main
                uint8_t r = bs.rgba[off + 0];
                uint8_t g = bs.rgba[off + 1];
                uint8_t b = bs.rgba[off + 2];
                uint8_t alpha = bs.rgba[off + 3];

                if (alpha == 0) continue;
                float a = alpha / 255.0f;

<<<<<<< HEAD
                int pixelOffset = destY * linesize + destX * 3;
=======
            int pixelOffset = destY * linesize + destX * 3;
>>>>>>> private/main
                uint8_t* dst = rgbData + pixelOffset;

                dst[0] = (uint8_t)(r * a + dst[0] * (1.0f - a));
                dst[1] = (uint8_t)(g * a + dst[1] * (1.0f - a));
                dst[2] = (uint8_t)(b * a + dst[2] * (1.0f - a));
            }
        }
    }
}

bool PlaybackEngine::openVideoCodec()
{
<<<<<<< HEAD
=======
    m_videoFallbackPending = false;
>>>>>>> private/main
    AVStream*          stream = m_formatCtx->streams[m_videoStreamIndex];
    AVCodecParameters* params = stream->codecpar;
    const AVCodec*     codec  = avcodec_find_decoder(params->codec_id);
    if (!codec) 
    {
        reportError(ErrorSeverity::Error, "No video decoder available for this file's codec.");
        return false;
    }

<<<<<<< HEAD
    m_videoCodecCtx = avcodec_alloc_context3(codec);
    if(!m_videoCodecCtx) return false;

    avcodec_parameters_to_context(m_videoCodecCtx, params);
    if(initHwDecoder())
    {
        m_videoCodecCtx->hw_device_ctx = av_buffer_ref(m_hwDeviceCtx);
        m_videoCodecCtx->opaque = this;
        m_videoCodecCtx->get_format = getHwFormat;
    }
    avcodec_open2(m_videoCodecCtx, codec, nullptr);

    m_width  = m_videoCodecCtx->width;
    m_height = m_videoCodecCtx->height;
=======
    const AVPacketSideData* matrixSideData = av_packet_side_data_get(
        stream->codecpar->coded_side_data,
        stream->codecpar->nb_coded_side_data,
        AV_PKT_DATA_DISPLAYMATRIX);
    m_displayRotationDegrees = 0.0;
    if (matrixSideData && matrixSideData->size >= 9 * sizeof(int32_t))
    {
        const double rotation = av_display_rotation_get(
            reinterpret_cast<const int32_t*>(matrixSideData->data));
        if (std::isfinite(rotation))
        {
            // Container rotation is usually a quarter turn. Snap tiny
            // floating point metadata noise to the nearest 90 degrees.
            m_displayRotationDegrees = std::round(rotation / 90.0) * -90.0;
            if (m_displayRotationDegrees > 180.0) m_displayRotationDegrees -= 360.0;
            if (m_displayRotationDegrees < -180.0) m_displayRotationDegrees += 360.0;
        }
    }

    const bool hwDeviceAvailable = initHwDecoder();
    m_videoDecodeMode.store(hwDeviceAvailable
        ? VideoDecodeMode::Unknown : VideoDecodeMode::Software);
    auto openDecoder = [this, codec, params](bool useHardware) -> int
    {
        m_videoCodecCtx = avcodec_alloc_context3(codec);
        if (!m_videoCodecCtx) return AVERROR(ENOMEM);

        int result = avcodec_parameters_to_context(m_videoCodecCtx, params);
        if (result < 0) return result;

        if (useHardware)
        {
            m_videoCodecCtx->hw_device_ctx = av_buffer_ref(m_hwDeviceCtx);
            if (!m_videoCodecCtx->hw_device_ctx) return AVERROR(ENOMEM);
            m_videoCodecCtx->opaque = this;
            m_videoCodecCtx->get_format = getHwFormat;
        }

        return avcodec_open2(m_videoCodecCtx, codec, nullptr);
    };

    int openResult = openDecoder(hwDeviceAvailable);
    if (openResult < 0 && hwDeviceAvailable)
    {
        char errBuf[AV_ERROR_MAX_STRING_SIZE] = {};
        av_strerror(openResult, errBuf, sizeof(errBuf));
        reportError(ErrorSeverity::Warning,
            std::string("Hardware video decoder setup failed; retrying with software decoding: ") + errBuf);
        avcodec_free_context(&m_videoCodecCtx);
        m_videoDecodeMode.store(VideoDecodeMode::Software);
        openResult = openDecoder(false);
    }

    if (openResult < 0)
    {
        char errBuf[AV_ERROR_MAX_STRING_SIZE] = {};
        av_strerror(openResult, errBuf, sizeof(errBuf));
        reportError(ErrorSeverity::Error,
            std::string("Could not open video decoder: ") + errBuf);
        avcodec_free_context(&m_videoCodecCtx);
        return false;
    }

    m_width  = m_videoCodecCtx->width;
    m_height = m_videoCodecCtx->height;
    m_lastDecodedVideoFrameMs.store(std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count());
>>>>>>> private/main

    if (m_assRenderer)
    {
        ass_set_frame_size(m_assRenderer, m_width, m_height);
        ass_set_storage_size(m_assRenderer, m_width, m_height);
<<<<<<< HEAD
=======
        m_assFrameWidth = m_width;
        m_assFrameHeight = m_height;
>>>>>>> private/main
    }

    m_swsCtx = nullptr; 
    return true;
}

<<<<<<< HEAD
void PlaybackEngine::setSubtitleFontScale(double scale)
{
    if (m_assRenderer)
    {
        ass_set_font_scale(m_assRenderer, scale);
    }
=======
bool PlaybackEngine::fallbackVideoDecoderToSoftware()
{
    if (!m_videoCodecCtx ||
        m_videoDecodeMode.load() != VideoDecodeMode::D3D11VA ||
        m_videoStreamIndex < 0)
        return false;

    const AVCodec* codec = m_videoCodecCtx->codec;
    AVCodecParameters* params =
        m_formatCtx->streams[m_videoStreamIndex]->codecpar;
    av_frame_unref(m_videoFrame);
    av_frame_unref(m_swFrame);
    avcodec_free_context(&m_videoCodecCtx);

    m_videoCodecCtx = avcodec_alloc_context3(codec);
    if (!m_videoCodecCtx)
        return false;

    int result = avcodec_parameters_to_context(m_videoCodecCtx, params);
    if (result >= 0)
        result = avcodec_open2(m_videoCodecCtx, codec, nullptr);
    if (result < 0)
    {
        char errBuf[AV_ERROR_MAX_STRING_SIZE] = {};
        av_strerror(result, errBuf, sizeof(errBuf));
        reportError(ErrorSeverity::Error,
            std::string("GPU video decoding failed and software fallback could not start: ") + errBuf);
        avcodec_free_context(&m_videoCodecCtx);
        return false;
    }

    m_videoDecodeMode.store(VideoDecodeMode::Software);
    m_videoQueue.reset();
    reportError(ErrorSeverity::Info,
        "GPU video decoding failed for this stream; continuing with software decoding.");
    return true;
}

void PlaybackEngine::setSubtitleFontScale(double scale)
{
    scale = std::clamp(scale, 0.5, 2.0);
    m_subtitleFontScale.store(scale);
    std::lock_guard<std::mutex> lock(m_subtitleMutex);
    if (m_assRenderer) ass_set_font_scale(m_assRenderer, scale);
}

double PlaybackEngine::getSubtitleFontScale() const
{
    return m_subtitleFontScale.load();
}

void PlaybackEngine::setSubtitleDelay(double seconds)
{
    m_subtitleDelaySeconds.store(std::clamp(seconds, -30.0, 30.0));
}

double PlaybackEngine::getSubtitleDelay() const
{
    return m_subtitleDelaySeconds.load();
}

void PlaybackEngine::setSubtitleVerticalOffset(double fraction)
{
    m_subtitleVerticalOffset.store(std::clamp(fraction, -0.5, 0.5));
}

double PlaybackEngine::getSubtitleVerticalOffset() const
{
    return m_subtitleVerticalOffset.load();
>>>>>>> private/main
}


bool PlaybackEngine::initHwDecoder()
{
    int result = av_hwdevice_ctx_create(&m_hwDeviceCtx, AV_HWDEVICE_TYPE_D3D11VA, nullptr, nullptr, 0 );
    if(result < 0)
    {
        reportError(ErrorSeverity::Info, "Hardware acceleration unavailable — using software decoding.");
        return false;
    }
    std::cout<<"[PlaybackEngine] D3D11VA hardware decoding  created successfully."<<std::endl;
    return true;
}

AVPixelFormat PlaybackEngine::getHwFormat(AVCodecContext* ctx, const AVPixelFormat* formats)
{
    for (const AVPixelFormat* p = formats; *p != AV_PIX_FMT_NONE; ++p)
    {
        if (*p == AV_PIX_FMT_D3D11)
        {
            PlaybackEngine* self = static_cast<PlaybackEngine*>(ctx->opaque);
<<<<<<< HEAD
            self->m_hwDecodeActive = true;
=======
            self->m_videoDecodeMode.store(VideoDecodeMode::D3D11VA);
>>>>>>> private/main
            std::cout << "[PlaybackEngine] Hardware pixel format negotiated: D3D11 decode ACTIVE." << std::endl;
            return AV_PIX_FMT_D3D11;
        }
    }
    PlaybackEngine* self = static_cast<PlaybackEngine*>(ctx->opaque);
    if (self)
    {
<<<<<<< HEAD
=======
        self->m_videoDecodeMode.store(VideoDecodeMode::Software);
>>>>>>> private/main
        self->reportError(ErrorSeverity::Info, "This video's format isn't supported by hardware acceleration — using software decoding.");
    }
    return formats[0];
}

bool PlaybackEngine::openAudioCodec()
{
<<<<<<< HEAD
    AVStream*          stream = m_formatCtx->streams[m_audioStreamIndex];
    AVCodecParameters* params = stream->codecpar;
    const AVCodec*     codec  = avcodec_find_decoder(params->codec_id);
    if (!codec) 
    {
        reportError(ErrorSeverity::Warning, "This file's audio format is not supported. Video will play without sound.");
        return false;
    }

    m_audioCodecCtx = avcodec_alloc_context3(codec);
    avcodec_parameters_to_context(m_audioCodecCtx, params);
    avcodec_open2(m_audioCodecCtx, codec, nullptr);

    m_sampleRate = params->sample_rate;
    m_channels   = params->ch_layout.nb_channels;

    m_swrCtx = swr_alloc();
    AVChannelLayout outLayout = AV_CHANNEL_LAYOUT_STEREO;

    av_opt_set_chlayout  (m_swrCtx, "in_chlayout",
                          &params->ch_layout, 0);
    av_opt_set_int       (m_swrCtx, "in_sample_rate",
                           m_sampleRate, 0);
    av_opt_set_sample_fmt(m_swrCtx, "in_sample_fmt",
                          (AVSampleFormat)params->format, 0);
    av_opt_set_chlayout  (m_swrCtx, "out_chlayout",
                          &outLayout, 0);
    av_opt_set_int       (m_swrCtx, "out_sample_rate",
                           44100, 0);
    av_opt_set_sample_fmt(m_swrCtx, "out_sample_fmt",
                           AV_SAMPLE_FMT_S16, 0);

    swr_init(m_swrCtx);
=======
    auto fail = [this](const std::string& message, int error = 0)
    {
        if (error < 0)
        {
            char errBuf[AV_ERROR_MAX_STRING_SIZE] = {};
            av_strerror(error, errBuf, sizeof(errBuf));
            reportError(ErrorSeverity::Warning, message + ": " + errBuf);
        }
        else
        {
            reportError(ErrorSeverity::Warning, message);
        }
        if (m_audioCodecCtx) avcodec_free_context(&m_audioCodecCtx);
        if (m_swrCtx) swr_free(&m_swrCtx);
        m_audioStreamIndex = -1;
        return false;
    };

    if (!m_formatCtx || m_audioStreamIndex < 0 ||
        m_audioStreamIndex >= (int)m_formatCtx->nb_streams)
        return fail("Audio stream is unavailable; continuing without audio.");

    AVStream*          stream = m_formatCtx->streams[m_audioStreamIndex];
    AVCodecParameters* params = stream->codecpar;
    const AVCodec*     codec  = avcodec_find_decoder(params->codec_id);
    if (!codec)
        return fail("No audio decoder is available for this stream; continuing without audio.");

    m_audioCodecCtx = avcodec_alloc_context3(codec);
    if (!m_audioCodecCtx)
        return fail("Could not allocate the audio decoder context; continuing without audio.", AVERROR(ENOMEM));

    int result = avcodec_parameters_to_context(m_audioCodecCtx, params);
    if (result < 0)
        return fail("Could not read audio stream parameters", result);

    result = avcodec_open2(m_audioCodecCtx, codec, nullptr);
    if (result < 0)
        return fail("Could not open the audio decoder", result);

    m_sampleRate = m_audioCodecCtx->sample_rate;
    if (m_audioCodecCtx->ch_layout.nb_channels <= 0)
    {
        av_channel_layout_uninit(&m_audioCodecCtx->ch_layout);
        av_channel_layout_default(&m_audioCodecCtx->ch_layout, 2);
    }
    m_channels   = m_audioCodecCtx->ch_layout.nb_channels;
    if (m_sampleRate <= 0 || m_channels <= 0)
        return fail("The audio stream has an invalid sample rate or channel layout.");

    m_swrCtx = swr_alloc();
    if (!m_swrCtx)
        return fail("Could not allocate the audio resampler; continuing without audio.", AVERROR(ENOMEM));

    AVChannelLayout outLayout = AV_CHANNEL_LAYOUT_STEREO;

    result = av_opt_set_chlayout(m_swrCtx, "in_chlayout",
                                 &m_audioCodecCtx->ch_layout, 0);
    if (result >= 0) result = av_opt_set_int(m_swrCtx, "in_sample_rate", m_sampleRate, 0);
    if (result >= 0) result = av_opt_set_sample_fmt(m_swrCtx, "in_sample_fmt",
                                                    m_audioCodecCtx->sample_fmt, 0);
    if (result >= 0) result = av_opt_set_chlayout(m_swrCtx, "out_chlayout", &outLayout, 0);
    if (result >= 0) result = av_opt_set_int(m_swrCtx, "out_sample_rate", 44100, 0);
    if (result >= 0) result = av_opt_set_sample_fmt(m_swrCtx, "out_sample_fmt",
                                                    AV_SAMPLE_FMT_S16, 0);
    if (result >= 0) result = swr_init(m_swrCtx);
    if (result < 0)
        return fail("Could not initialize audio conversion", result);

>>>>>>> private/main
    return true;
}

void PlaybackEngine::play()
{
    if (!m_isOpen.load()) return;

<<<<<<< HEAD
=======
    m_paused.store(false);
>>>>>>> private/main
    m_videoQueue.reset();
    m_audioQueue.reset();
    m_avSync.start();
    m_running.store(true);
    m_startPts = -1.0;

    m_decodeThread = std::thread(&PlaybackEngine::decodeLoop, this);
    std::cout << "[PlaybackEngine] Playing." << std::endl;
}

void PlaybackEngine::pause()
{
    m_paused.store(true);
}

void PlaybackEngine::resume()
{
    m_paused.store(false);
}

bool PlaybackEngine::isPaused() const
{
    return m_paused.load();
}

void PlaybackEngine::requestSeek(double targetSeconds)
{
    if(targetSeconds < 0.0 ) targetSeconds = 0.0;
    if(targetSeconds > m_duration) targetSeconds = m_duration;
    
    m_seekTarget.store(targetSeconds);
    m_seekRequested.store(true);
}

void PlaybackEngine::performSeek(double targetSeconds)
{
<<<<<<< HEAD
    std::cout << "[PlaybackEngine] Seeking to " << targetSeconds << "s" <<std::endl;

    int64_t Target =  (int64_t)(targetSeconds * AV_TIME_BASE);

    int result = av_seek_frame(m_formatCtx, -1, Target, AVSEEK_FLAG_BACKWARD);
=======
    std::cout << "[PlaybackEngine] Seeking to " << targetSeconds << "s" << std::endl;

    int64_t Target = static_cast<int64_t>(
        (targetSeconds + m_mediaStartTime) * AV_TIME_BASE);

    int result = avformat_seek_file(m_formatCtx, -1, INT64_MIN, Target,
                                    INT64_MAX, AVSEEK_FLAG_BACKWARD);
    if (result < 0)
        result = av_seek_frame(m_formatCtx, -1, Target, AVSEEK_FLAG_BACKWARD);
>>>>>>> private/main

    if(result < 0){
        std::cout << "[PlaybackEngine] Seek failed." << std::endl;
        return;
    }

<<<<<<< HEAD
    if (m_assTrack)
        {
            std::lock_guard<std::mutex> lock(m_subtitleMutex);
            ass_free_track(m_assTrack);
            m_assTrack = ass_new_track(m_assLibrary);
            if (m_subtitleCodecCtx && m_subtitleCodecCtx->subtitle_header
                && m_subtitleCodecCtx->subtitle_header_size > 0)
            {
                ass_process_codec_private(m_assTrack,
                    (char*)m_subtitleCodecCtx->subtitle_header,
                    m_subtitleCodecCtx->subtitle_header_size);
            }
        }

        {
            std::lock_guard<std::mutex> lock(m_subtitleMutex);
            m_bitmapSubtitles.clear();
        }

    if(m_videoCodecCtx) avcodec_flush_buffers(m_videoCodecCtx);
    if(m_audioCodecCtx) avcodec_flush_buffers(m_audioCodecCtx);
=======
    // Discard packets buffered by the demuxer before the seek. Not all
    // formats leave identical internal read state after av_seek_frame().
    avformat_flush(m_formatCtx);

    // Keep timed text events: they use absolute media timestamps and must
    // remain available after seeking, especially for externally loaded tracks.
    {
        std::lock_guard<std::mutex> lock(m_subtitleMutex);
        m_bitmapSubtitles.clear();
    }

    if(m_videoCodecCtx) avcodec_flush_buffers(m_videoCodecCtx);
    if(m_audioCodecCtx) avcodec_flush_buffers(m_audioCodecCtx);
    if (m_swrCtx)
    {
        swr_close(m_swrCtx);
        const int resampleReset = swr_init(m_swrCtx);
        if (resampleReset < 0)
            reportError(ErrorSeverity::Warning,
                "Could not reset audio resampler after seeking.");
    }
>>>>>>> private/main

    m_videoQueue.reset();
    m_audioQueue.reset();

<<<<<<< HEAD
    m_startPts = -1.0;
    m_avSync.stop();
    m_avSync.start();

    m_avSync.requestClockReset();

    std::cout << "[PlaybackEngine] Seek completed."<<std::endl;
=======
    m_videoClockResetRequested.store(true);
    m_seekVideoReady.store(m_videoStreamIndex < 0);
    m_seekAudioReady.store(m_audioStreamIndex < 0);
    m_seekRecoveryActive.store(true);
    m_avSync.stop();
    m_avSync.start();
    m_avSync.requestClockReset(true);

    std::cout << "[PlaybackEngine] Seek completed." << std::endl;
>>>>>>> private/main
}

void PlaybackEngine::requestSubtitleTrackChange(int streamIndex)
{
    m_subtitleTrackChangeTarget.store(streamIndex);
    m_subtitleTrackChangeRequest.store(true);
}

int PlaybackEngine::getCurrentSubtitleStreamIndex() const
{
    return m_subtitleStreamIndex;
}

<<<<<<< HEAD
void PlaybackEngine::performSubtitleTrackChange(int newStreamIndex)
{
    if (newStreamIndex == m_subtitleStreamIndex) return;
=======
std::string PlaybackEngine::getExternalSubtitleFilePath() const
{
    std::lock_guard<std::mutex> lock(m_subtitleMutex);
    return m_externalSubtitleFilePath;
}

void PlaybackEngine::performSubtitleTrackChange(int newStreamIndex)
{
    if (newStreamIndex == m_subtitleStreamIndex)
    {
        if (newStreamIndex != -1) return;
        std::lock_guard<std::mutex> lock(m_subtitleMutex);
        if (m_externalSubtitleFilePath.empty()) return;
    }
>>>>>>> private/main

    std::cout << "[Timing] performAudioTrackChange STARTED at "
           << std::chrono::steady_clock::now().time_since_epoch().count() << std::endl;

    if (m_subtitleCodecCtx)
    {
        avcodec_free_context(&m_subtitleCodecCtx);
        m_subtitleCodecCtx = nullptr;
    }

    {
        std::lock_guard<std::mutex> lock(m_subtitleMutex);
        if (m_assTrack)
        {
            ass_free_track(m_assTrack);
            m_assTrack = nullptr;
        }
        m_bitmapSubtitles.clear();
<<<<<<< HEAD
=======
        m_externalSubtitleFilePath.clear();
>>>>>>> private/main
    }

    m_subtitleStreamIndex = newStreamIndex;

    if (m_subtitleStreamIndex >= 0)
    {
        openSubtitleCodec();
    }

    std::cout << "[PlaybackEngine] Switched subtitle track to stream index "
              << m_subtitleStreamIndex << std::endl;

    std::cout << "[Timing] performAudioTrackChange FINISHED at "
           << std::chrono::steady_clock::now().time_since_epoch().count() << std::endl;
}

void PlaybackEngine::requestLoadSubtitleFile(const std::string& filepath)
{
    {
        std::lock_guard<std::mutex> lock(m_pendingSubtitleFileMutex);
        m_pendingSubtitleFilePath = filepath;
    }
    m_subtitleFileLoadRequested.store(true);
}

void PlaybackEngine::performLoadSubtitleFile(const std::string& filepath)
{
    if (!m_assLibrary) return;

<<<<<<< HEAD
=======
    auto installTrack = [this, &filepath](ASS_Track* track)
    {
        if (m_subtitleCodecCtx) avcodec_free_context(&m_subtitleCodecCtx);
        m_subtitleStreamIndex = -1;
        m_plainTextSubtitleReadOrder = 2000000;
        {
            std::lock_guard<std::mutex> lock(m_subtitleMutex);
            if (m_assTrack) ass_free_track(m_assTrack);
            m_assTrack = track;
            m_bitmapSubtitles.clear();
            m_externalSubtitleFilePath = filepath;
        }
        m_videoQueue.reset();
        std::cout << "[PlaybackEngine] Loaded external subtitle file: "
                  << filepath << std::endl;
    };

    std::string extension;
    const size_t extensionDot = filepath.find_last_of('.');
    if (extensionDot != std::string::npos)
        extension = filepath.substr(extensionDot);
    std::transform(extension.begin(), extension.end(), extension.begin(),
        [](unsigned char ch) { return (char)std::tolower(ch); });

    if (extension == ".srt" || extension == ".vtt")
    {
        std::string error;
        ASS_Track* track = loadTextSubtitleTrack(m_assLibrary, filepath, error);
        if (!track)
        {
            reportError(ErrorSeverity::Warning,
                error.empty() ? "Could not load the external subtitle file." : error);
            return;
        }
        installTrack(track);
        return;
    }

>>>>>>> private/main
    std::ifstream file(filepath, std::ios::binary);
    if (!file.is_open())
    {
        std::cout << "[PlaybackEngine] Could not open subtitle file: " << filepath << std::endl;
        return;
    }

    std::string content(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>()
    );
    file.close();
    if (content.size() >= 3 &&
    (unsigned char)content[0] == 0xEF &&
    (unsigned char)content[1] == 0xBB &&
    (unsigned char)content[2] == 0xBF)
    {
        content.erase(0, 3);
        std::cout << "[PlaybackEngine] Stripped UTF-8 BOM from subtitle file." << std::endl;
    }


    if (content.empty())
    {
        std::cout << "[PlaybackEngine] Subtitle file is empty: " << filepath << std::endl;
        return;
    }

    ASS_Track* newTrack = ass_read_memory(
        m_assLibrary,
        const_cast<char*>(content.data()),
        content.size(),
        (char*)"UTF-8"
    );

    if (!newTrack)
    {
        reportError(ErrorSeverity::Warning, "Could not load this subtitle file — it may be corrupted or in an unsupported format.");
        return;
    }

<<<<<<< HEAD
    if (m_subtitleCodecCtx)
    {
        avcodec_free_context(&m_subtitleCodecCtx);
        m_subtitleCodecCtx = nullptr;
    }
    m_subtitleStreamIndex = -1;

    {
        std::lock_guard<std::mutex> lock(m_subtitleMutex);
        if (m_assTrack)
        {
            ass_free_track(m_assTrack);
        }
        m_assTrack = newTrack;
    }

    m_videoQueue.reset();

    std::cout << "[PlaybackEngine] Loaded external subtitle file: " << filepath << std::endl;
=======
    installTrack(newTrack);
>>>>>>> private/main
}

void PlaybackEngine::performAudioTrackChange(int newStreamIndex)
{
    if (newStreamIndex == m_audioStreamIndex || newStreamIndex < 0) return;

    std::cout << "[Timing] performAudioTrackChange STARTED at "
           << std::chrono::steady_clock::now().time_since_epoch().count() << std::endl;

    m_audioQueue.interrupt();

    if (m_audioCodecCtx)
    {
        avcodec_free_context(&m_audioCodecCtx);
        m_audioCodecCtx = nullptr;
    }
    if (m_swrCtx)
    {
        swr_free(&m_swrCtx);
        m_swrCtx = nullptr;
    }

    m_audioStreamIndex = newStreamIndex;

    if (m_audioStreamIndex >= 0)
    {
        openAudioCodec();
    }

    m_audioQueue.clearInterrupt();

    std::cout << "[PlaybackEngine] Switched audio track to stream index "
              << m_audioStreamIndex << std::endl;
    std::cout << "[Timing] performAudioTrackChange FINISHED at "
           << std::chrono::steady_clock::now().time_since_epoch().count() << std::endl;
}

void PlaybackEngine::cancelPendingAudioSwitch()
{
    if (m_pendingAudioCodecCtx) { avcodec_free_context(&m_pendingAudioCodecCtx); m_pendingAudioCodecCtx = nullptr; }
    if (m_pendingSwrCtx)        { swr_free(&m_pendingSwrCtx); m_pendingSwrCtx = nullptr; }
    if (m_pendingAudioFrame)    { av_frame_free(&m_pendingAudioFrame); m_pendingAudioFrame = nullptr; }
    m_audioSwitchPending = false;
    m_pendingAudioStreamIndex = -1;
}

void PlaybackEngine::decodePendingAudioPacket(AVPacket* packet)
{
     if (!m_pendingAudioCodecCtx || !m_pendingSwrCtx) return;

    if (avcodec_send_packet(m_pendingAudioCodecCtx, packet) < 0) return;
    if (avcodec_receive_frame(m_pendingAudioCodecCtx, m_pendingAudioFrame) < 0) return;

    double pts = 0.0;
    if (m_pendingAudioFrame->pts != AV_NOPTS_VALUE)
    {
        AVStream* stream = m_formatCtx->streams[m_pendingAudioStreamIndex];
        pts = (double)m_pendingAudioFrame->pts * av_q2d(stream->time_base);
    }

    int outSamples = swr_get_out_samples(m_pendingSwrCtx, m_pendingAudioFrame->nb_samples);
    int bufSize = outSamples * 2 * sizeof(int16_t);
    std::vector<uint8_t> buffer(bufSize);
    uint8_t* outPtr = buffer.data();

    int converted = swr_convert(
        m_pendingSwrCtx, &outPtr, outSamples,
        (const uint8_t**)m_pendingAudioFrame->data, m_pendingAudioFrame->nb_samples);

    av_frame_unref(m_pendingAudioFrame);
    if (converted <= 0) return;


    if (m_audioCodecCtx) { avcodec_free_context(&m_audioCodecCtx); m_audioCodecCtx = nullptr; }
    if (m_swrCtx)        { swr_free(&m_swrCtx); m_swrCtx = nullptr; }

    m_audioCodecCtx   = m_pendingAudioCodecCtx;
    m_swrCtx          = m_pendingSwrCtx;
    m_audioStreamIndex = m_pendingAudioStreamIndex;

    m_pendingAudioCodecCtx = nullptr;
    m_pendingSwrCtx        = nullptr;
    m_audioSwitchPending   = false;

    m_audioQueue.reset(); 
    AudioFrame af;
    af.pts        = pts;
    af.sampleRate = 44100;
    af.channels   = 2;
    int actualSize = converted * 2 * sizeof(int16_t);
    af.data.resize(actualSize);
    std::memcpy(af.data.data(), buffer.data(), actualSize);
    m_audioQueue.push(std::move(af));
    m_avSync.requestClockReset(); 

    std::cout << "[PlaybackEngine] Audio track switch complete -> stream "
              << m_audioStreamIndex << std::endl;
}


void PlaybackEngine::requestAudioTrackChange(int streamIndex)
{
    m_audioTrackChangeTarget.store(streamIndex);
    m_audioTrackChangeRequest.store(true);
}

int PlaybackEngine::getCurrentAudioStreamIndex() const
{
    return m_audioStreamIndex;
}

void PlaybackEngine::setLoopEnabled(bool enabled)
{
    m_loopEnabled.store(enabled);
}

bool PlaybackEngine::isLoopEnabled() const
{
    return m_loopEnabled.load();
}


void PlaybackEngine::stop()
{
    m_running.store(false);
<<<<<<< HEAD
=======
    m_paused.store(false);
>>>>>>> private/main
    m_avSync.stop();

    m_videoQueue.stop();
    m_audioQueue.stop();

    if (m_decodeThread.joinable())
        m_decodeThread.join();

<<<<<<< HEAD
    if (m_rgbBuffer)
    {
        av_free(m_rgbBuffer);
        m_rgbBuffer = nullptr;
    }
    if (m_videoFrameRGB)
    {
        av_frame_free(&m_videoFrameRGB);
        m_videoFrameRGB = nullptr;
    }
=======
    m_seekRequested.store(false);
    m_videoClockResetRequested.store(false);
    m_seekRecoveryActive.store(false);
    m_seekVideoReady.store(false);
    m_seekAudioReady.store(false);

>>>>>>> private/main
    if (m_videoFrame)
    {
        av_frame_free(&m_videoFrame);
        m_videoFrame = nullptr;
    }
    if (m_audioFrame)
    {
        av_frame_free(&m_audioFrame);
        m_audioFrame = nullptr;
    }
    if (m_swsCtx)
    {
        sws_freeContext(m_swsCtx);
        m_swsCtx = nullptr;
    }
    if (m_swrCtx)
    {
        swr_free(&m_swrCtx);
        m_swrCtx = nullptr;
    }
    if (m_videoCodecCtx)
    {
        avcodec_free_context(&m_videoCodecCtx);
        m_videoCodecCtx = nullptr;
    }
    if (m_audioCodecCtx)
    {
        avcodec_free_context(&m_audioCodecCtx);
        m_audioCodecCtx = nullptr;
    }
    if (m_formatCtx)
    {
        avformat_close_input(&m_formatCtx);
        m_formatCtx = nullptr;
    }
    if(m_swFrame)
    {
        av_frame_free(&m_swFrame);
        m_swFrame = nullptr;
    }
    if(m_hwDeviceCtx)
    {
        av_buffer_unref(&m_hwDeviceCtx);
        m_hwDeviceCtx = nullptr;
    }

<<<<<<< HEAD
    if (m_assTrack)
    {
        ass_free_track(m_assTrack);
        m_assTrack = nullptr;
=======
    {
        std::lock_guard<std::mutex> lock(m_subtitleMutex);
        if (m_assTrack)
        {
            ass_free_track(m_assTrack);
            m_assTrack = nullptr;
        }
        m_bitmapSubtitles.clear();
        m_externalSubtitleFilePath.clear();
>>>>>>> private/main
    }
    if (m_subtitleCodecCtx)
    {
        avcodec_free_context(&m_subtitleCodecCtx);
        m_subtitleCodecCtx = nullptr;
    }
    m_subtitleStreamIndex = -1;

<<<<<<< HEAD
    m_hwDecodeActive = false;
=======
    m_videoDecodeMode.store(VideoDecodeMode::Unknown);
    m_videoFallbackPending = false;
    m_decodedVideoFrameCount.store(0);
    m_renderedVideoFrameCount.store(0);
    m_lastDecodedVideoFrameMs.store(0);
>>>>>>> private/main

    cancelPendingAudioSwitch();
    std::lock_guard<std::mutex> lock(m_subtitleMutex);
    m_bitmapSubtitles.clear();

    m_isOpen.store(false);
    std::cout << "[PlaybackEngine] Stopped." << std::endl;
}

bool PlaybackEngine::isOpen() const
{
    return m_isOpen.load();
}

void PlaybackEngine::decodeLoop()
{
    AVPacket* packet = av_packet_alloc();

    while (m_running.load())
{
<<<<<<< HEAD
    if (m_seekRequested.load())
=======
    if (!m_seekRecoveryActive.load() && m_seekRequested.exchange(false))
>>>>>>> private/main
    {
        m_videoQueue.interrupt();
        m_audioQueue.interrupt();
        double target = m_seekTarget.load();
        performSeek(target);
        m_videoQueue.clearInterrupt();
        m_audioQueue.clearInterrupt();
<<<<<<< HEAD
        m_seekRequested.store(false);
=======
>>>>>>> private/main
        continue;
    }

    if (m_audioTrackChangeRequest.load())
    {
        m_videoQueue.interrupt();
        m_audioQueue.interrupt();
        int target = m_audioTrackChangeTarget.load();
        performAudioTrackChange(target);
        m_videoQueue.clearInterrupt();
        m_audioQueue.clearInterrupt();
        m_audioTrackChangeRequest.store(false);
        continue;
    }

    if (m_subtitleTrackChangeRequest.load())
    {
        m_videoQueue.interrupt();
        m_audioQueue.interrupt();
        int target = m_subtitleTrackChangeTarget.load();
        performSubtitleTrackChange(target);
        m_videoQueue.clearInterrupt();
        m_audioQueue.clearInterrupt();
        m_subtitleTrackChangeRequest.store(false);
        continue;
    }

    if (m_subtitleFileLoadRequested.load())
    {
        m_videoQueue.interrupt();
        m_audioQueue.interrupt();

        std::string path;
        {
            std::lock_guard<std::mutex> lock(m_pendingSubtitleFileMutex);
            path = m_pendingSubtitleFilePath;
        }
        performLoadSubtitleFile(path);

        m_videoQueue.clearInterrupt();
        m_audioQueue.clearInterrupt();
        m_subtitleFileLoadRequested.store(false);
        continue;
    }

    int result = av_read_frame(m_formatCtx, packet);
    if (result < 0)
    {
<<<<<<< HEAD
=======
        m_seekRecoveryActive.store(false);
>>>>>>> private/main
        if (m_loopEnabled.load())
            {
                std::cout << "[DecodeLoop] EOF reached — looping back to start." << std::endl;
                performSeek(0.0);
                continue;
            }

            std::cout << "[DecodeLoop] EOF reached — flushing decoders." << std::endl;
            break;
    }

    if (packet->stream_index == m_videoStreamIndex)
        decodeVideoPacket(packet);
    else if (packet->stream_index == m_audioStreamIndex)
        decodeAudioPacket(packet);
    else if (m_audioSwitchPending && packet->stream_index == m_pendingAudioStreamIndex)
        decodePendingAudioPacket(packet);
    else if (packet->stream_index == m_subtitleStreamIndex)
    decodeSubtitlePacket(packet);

    av_packet_unref(packet);
}

    decodeVideoPacket(nullptr);
    if (m_audioCodecCtx)
        decodeAudioPacket(nullptr);

    av_packet_free(&packet);

    while (m_running.load() &&
           (!m_videoQueue.empty() || !m_audioQueue.empty()))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    m_running.store(false);
}

void PlaybackEngine::setErrorCallback(ErrorCallback callback)
{
    m_errorCallback = callback;
}

void PlaybackEngine::reportError(ErrorSeverity severity, const std::string& message)
{
    std::cout << "[PlaybackEngine] " << message << std::endl;
    if (m_errorCallback)
    {
        m_errorCallback(severity, message);
    }
}

std::vector<AudioTrackInfo> PlaybackEngine::getAudioTracks() const
{
    std::vector<AudioTrackInfo> tracks;
    if (!m_formatCtx) return tracks;

    for (unsigned int i = 0; i < m_formatCtx->nb_streams; i++)
    {
        AVStream* stream = m_formatCtx->streams[i];
        if (stream->codecpar->codec_type == AVMEDIA_TYPE_AUDIO)
        {
            AudioTrackInfo info;
            info.streamIndex = (int)i;

            AVDictionaryEntry* lang = av_dict_get(stream->metadata, "language", nullptr, 0);
            info.language = lang ? lang->value : "und";
<<<<<<< HEAD
=======
            AVDictionaryEntry* title = av_dict_get(stream->metadata, "title", nullptr, 0);
            info.title = title ? title->value : "";
            info.channelCount = stream->codecpar->ch_layout.nb_channels;
            info.sampleRate = stream->codecpar->sample_rate;
            info.isDefault = (stream->disposition & AV_DISPOSITION_DEFAULT) != 0;
            info.isCommentary = (stream->disposition & AV_DISPOSITION_COMMENT) != 0;
>>>>>>> private/main

            const AVCodec* codec = avcodec_find_decoder(stream->codecpar->codec_id);
            info.codecName = codec ? codec->name : "unknown";

            tracks.push_back(info);
        }
    }
    return tracks;
}

std::vector<SubtitleTrackInfo> PlaybackEngine::getSubtitleTracks() const
{
    std::vector<SubtitleTrackInfo> tracks;
    if (!m_formatCtx) return tracks;

    for (unsigned int i = 0; i < m_formatCtx->nb_streams; i++)
    {
        AVStream* stream = m_formatCtx->streams[i];
        if (stream->codecpar->codec_type == AVMEDIA_TYPE_SUBTITLE)
        {
            SubtitleTrackInfo info;
            info.streamIndex = (int)i;

            AVDictionaryEntry* lang = av_dict_get(stream->metadata, "language", nullptr, 0);
            info.language = lang ? lang->value : "und";
<<<<<<< HEAD
=======
            AVDictionaryEntry* title = av_dict_get(stream->metadata, "title", nullptr, 0);
            info.title = title ? title->value : "";
            info.isDefault = (stream->disposition & AV_DISPOSITION_DEFAULT) != 0;
            info.isForced = (stream->disposition & AV_DISPOSITION_FORCED) != 0;
            info.isHearingImpaired = (stream->disposition & AV_DISPOSITION_HEARING_IMPAIRED) != 0;
>>>>>>> private/main

            const AVCodec* codec = avcodec_find_decoder(stream->codecpar->codec_id);
            info.codecName = codec ? codec->name : "unknown";

            tracks.push_back(info);
        }
    }
    return tracks;
}



void PlaybackEngine::decodeVideoPacket(AVPacket* packet)
{
<<<<<<< HEAD
    int result = avcodec_send_packet(m_videoCodecCtx, packet);
    if (result < 0 && packet != nullptr) return;
=======
    if (!m_videoCodecCtx || !m_videoFrame) return;

    if (m_videoDecodeMode.load() == VideoDecodeMode::D3D11VA &&
        !m_videoFallbackPending)
    {
        const int64_t nowMs = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count();
        const int64_t lastFrameMs = m_lastDecodedVideoFrameMs.load();
        if (lastFrameMs > 0 && nowMs - lastFrameMs > 1500)
        {
            m_videoFallbackPending = true;
            reportError(ErrorSeverity::Info,
                "D3D11 produced no video frames for 1.5 seconds; switching at the next keyframe.");
        }
    }

    // Software decoding must restart at a keyframe so inter-frame codecs
    // have the reference pictures they need after a D3D11 failure.
    if (m_videoFallbackPending && packet && (packet->flags & AV_PKT_FLAG_KEY))
    {
        if (fallbackVideoDecoderToSoftware())
            m_videoFallbackPending = false;
    }

    int result = avcodec_send_packet(m_videoCodecCtx, packet);
    if (result < 0 && packet != nullptr)
    {
        if (m_videoDecodeMode.load() == VideoDecodeMode::D3D11VA)
            m_videoFallbackPending = true;
        if (m_videoFallbackPending && (packet->flags & AV_PKT_FLAG_KEY) &&
            fallbackVideoDecoderToSoftware())
        {
            m_videoFallbackPending = false;
            decodeVideoPacket(packet);
        }
        return;
    }
>>>>>>> private/main

    while (true)
    {
        result = avcodec_receive_frame(m_videoCodecCtx, m_videoFrame);
        if (result == AVERROR(EAGAIN) || result == AVERROR_EOF) break;
<<<<<<< HEAD
        if (result < 0) break;

        double pts = 0.0;
        if (m_videoFrame->pts != AV_NOPTS_VALUE)
        {
            AVStream* stream = m_formatCtx->streams[m_videoStreamIndex];
            pts = (double)m_videoFrame->pts * av_q2d(stream->time_base);
=======
        if (result < 0)
        {
            if (m_videoDecodeMode.load() == VideoDecodeMode::D3D11VA)
                m_videoFallbackPending = true;
            if (m_videoFallbackPending && packet &&
                (packet->flags & AV_PKT_FLAG_KEY) &&
                fallbackVideoDecoderToSoftware())
            {
                m_videoFallbackPending = false;
                decodeVideoPacket(packet);
            }
            break;
        }

        double pts = 0.0;
        int64_t frameTimestamp = m_videoFrame->best_effort_timestamp;
        if (frameTimestamp == AV_NOPTS_VALUE) frameTimestamp = m_videoFrame->pts;
        if (frameTimestamp == AV_NOPTS_VALUE && packet)
            frameTimestamp = packet->pts != AV_NOPTS_VALUE ? packet->pts : packet->dts;
        const bool hasTimestamp = frameTimestamp != AV_NOPTS_VALUE;
        if (hasTimestamp)
        {
            AVStream* stream = m_formatCtx->streams[m_videoStreamIndex];
            pts = (double)frameTimestamp * av_q2d(stream->time_base) - m_mediaStartTime;
>>>>>>> private/main
        }

        AVFrame* scaleSource = m_videoFrame;

        if (m_videoFrame->format == AV_PIX_FMT_D3D11)
        {
            int transferResult = av_hwframe_transfer_data(m_swFrame, m_videoFrame, 0);
            if (transferResult < 0)
            {
<<<<<<< HEAD
                std::cout << "[PlaybackEngine] Failed to transfer hardware frame." << std::endl;
                av_frame_unref(m_videoFrame);
=======
                av_frame_unref(m_videoFrame);
                if (!m_videoFallbackPending)
                {
                    m_videoFallbackPending = true;
                    reportError(ErrorSeverity::Info,
                        "GPU frame transfer failed; switching to software decoding at the next keyframe.");
                }
>>>>>>> private/main
                continue;
            }
            scaleSource = m_swFrame;
        }

<<<<<<< HEAD
        if (!m_swsCtx)
        {
            m_swsCtx = sws_getContext(
                m_width, m_height, (AVPixelFormat)scaleSource->format,
                m_width, m_height, AV_PIX_FMT_RGB24,
                SWS_BILINEAR, nullptr, nullptr, nullptr
            );
        }

=======
        const int frameWidth = scaleSource->width;
        const int frameHeight = scaleSource->height;
        const int targetWidth = m_videoOutputWidth.load();
        const int targetHeight = m_videoOutputHeight.load();
        const double resizeFactor = std::min(
            1.0,
            std::min((double)targetWidth / frameWidth,
                     (double)targetHeight / frameHeight));
        const int outputWidth = std::max(1, (int)std::lround(frameWidth * resizeFactor));
        const int outputHeight = std::max(1, (int)std::lround(frameHeight * resizeFactor));
        m_swsCtx = sws_getCachedContext(
            m_swsCtx,
            frameWidth, frameHeight, (AVPixelFormat)scaleSource->format,
            outputWidth, outputHeight, AV_PIX_FMT_RGB24,
            SWS_FAST_BILINEAR, nullptr, nullptr, nullptr);
        if (!m_swsCtx)
        {
            reportError(ErrorSeverity::Warning, "Could not initialize video frame conversion.");
            if (scaleSource == m_swFrame) av_frame_unref(m_swFrame);
            av_frame_unref(m_videoFrame);
            continue;
        }

        const int* colorCoefficients = sws_getCoefficients(
            swscaleColorspaceFor(scaleSource->colorspace));
        const int sourceIsFullRange =
            scaleSource->color_range == AVCOL_RANGE_JPEG ? 1 : 0;
        // RGB output uses full range; preserve the source matrix/range while
        // converting YUV frames instead of relying on libswscale defaults.
        sws_setColorspaceDetails(m_swsCtx,
            colorCoefficients, sourceIsFullRange,
            colorCoefficients, 1,
            0, 1 << 16, 1 << 16);

        VideoFrame vf;
        vf.width = outputWidth;
        vf.height = outputHeight;
        vf.linesize = outputWidth * 3;
        vf.pts = pts;
        AVRational sampleAspect = scaleSource->sample_aspect_ratio;
        if (sampleAspect.num <= 0 || sampleAspect.den <= 0)
        {
            AVStream* stream = m_formatCtx->streams[m_videoStreamIndex];
            sampleAspect = stream->sample_aspect_ratio;
        }
        if (sampleAspect.num <= 0 || sampleAspect.den <= 0)
            sampleAspect = m_videoCodecCtx->sample_aspect_ratio;
        vf.displayAspectRatio = (double)frameWidth / frameHeight;
        if (sampleAspect.num > 0 && sampleAspect.den > 0)
            vf.displayAspectRatio *= av_q2d(sampleAspect);
        vf.displayRotationDegrees = m_displayRotationDegrees;
        vf.data.resize((size_t)vf.linesize * outputHeight);
        uint8_t* rgbData[4] = { vf.data.data(), nullptr, nullptr, nullptr };
        int rgbLinesize[4] = { vf.linesize, 0, 0, 0 };

>>>>>>> private/main
        sws_scale(
            m_swsCtx,
            scaleSource->data,
            scaleSource->linesize,
<<<<<<< HEAD
            0, m_height,
            m_videoFrameRGB->data,
            m_videoFrameRGB->linesize
        );

    

        VideoFrame vf;
        vf.width    = m_width;
        vf.height   = m_height;
        vf.linesize = m_videoFrameRGB->linesize[0];
        vf.pts      = pts;

        int dataSize = vf.linesize * m_height;
        vf.data.resize(dataSize);
        std::memcpy(vf.data.data(),
                    m_videoFrameRGB->data[0], dataSize);

        m_videoQueue.push(std::move(vf));
=======
            0, frameHeight,
            rgbData,
            rgbLinesize
        );

        // Keep frame order and apply back-pressure. Dropping the oldest
        // decoded frames here lets the decoder run seconds ahead of audio
        // after a seek, which looks like a fast-forward jump.
        if (m_videoQueue.push(std::move(vf)))
        {
            m_decodedVideoFrameCount.fetch_add(1);
            m_lastDecodedVideoFrameMs.store(std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now().time_since_epoch()).count());
            if (m_seekRecoveryActive.load())
            {
                m_seekVideoReady.store(true);
                if (m_seekAudioReady.load())
                    m_seekRecoveryActive.store(false);
            }
        }
>>>>>>> private/main
        if (scaleSource == m_swFrame)
        {
            av_frame_unref(m_swFrame);
        }
        av_frame_unref(m_videoFrame);
    }
}

void PlaybackEngine::decodeAudioPacket(AVPacket* packet)
{
    if (!m_audioCodecCtx || !m_swrCtx) return;

    int result = avcodec_send_packet(m_audioCodecCtx, packet);
    if (result < 0 && packet != nullptr) return;

    while (true)
    {
        result = avcodec_receive_frame(m_audioCodecCtx, m_audioFrame);
        if (result == AVERROR(EAGAIN) || result == AVERROR_EOF) break;
        if (result < 0) break;

        double pts = 0.0;
<<<<<<< HEAD
        if (m_audioFrame->pts != AV_NOPTS_VALUE)
        {
            AVStream* stream = m_formatCtx->streams[m_audioStreamIndex];
            pts = (double)m_audioFrame->pts * av_q2d(stream->time_base);
=======
        int64_t frameTimestamp = m_audioFrame->best_effort_timestamp;
        if (frameTimestamp == AV_NOPTS_VALUE) frameTimestamp = m_audioFrame->pts;
        if (frameTimestamp == AV_NOPTS_VALUE && packet)
            frameTimestamp = packet->pts != AV_NOPTS_VALUE ? packet->pts : packet->dts;
        const bool hasTimestamp = frameTimestamp != AV_NOPTS_VALUE;
        if (hasTimestamp)
        {
            AVStream* stream = m_formatCtx->streams[m_audioStreamIndex];
            pts = (double)frameTimestamp * av_q2d(stream->time_base) - m_mediaStartTime;
>>>>>>> private/main
        }

        int outSamples = swr_get_out_samples(
            m_swrCtx, m_audioFrame->nb_samples);
<<<<<<< HEAD
=======
        if (outSamples <= 0 || outSamples > INT_MAX / (2 * (int)sizeof(int16_t)))
        {
            av_frame_unref(m_audioFrame);
            continue;
        }
>>>>>>> private/main
        int bufSize = outSamples * 2 * sizeof(int16_t);

        std::vector<uint8_t> buffer(bufSize);
        uint8_t* outPtr = buffer.data();

        int converted = swr_convert(
            m_swrCtx,
            &outPtr,
            outSamples,
            (const uint8_t**)m_audioFrame->data,
            m_audioFrame->nb_samples
        );

        if (converted > 0)
        {
            AudioFrame af;
            af.pts        = pts;
            af.sampleRate = 44100;
            af.channels   = 2;
            int actualSize = converted * 2 * sizeof(int16_t);
            af.data.resize(actualSize);
            std::memcpy(af.data.data(), buffer.data(), actualSize);
<<<<<<< HEAD
            m_audioQueue.push(std::move(af));
=======
            if (m_audioQueue.push(std::move(af)) && m_seekRecoveryActive.load())
            {
                m_seekAudioReady.store(true);
                if (m_seekVideoReady.load())
                    m_seekRecoveryActive.store(false);
            }
>>>>>>> private/main
        }

        av_frame_unref(m_audioFrame);
    }
}

void PlaybackEngine::renderNextFrame()
{
    if (!m_isOpen.load()) return;
    if (m_paused.load()) return;
<<<<<<< HEAD

    VideoFrame frame;
    if (!m_videoQueue.peek(frame))
=======
    if (!m_videoCodecCtx) return;

    // The decoder thread requests a clock restart after seeks. Reset render
    // timing here so only the render thread touches its wall-clock anchor.
    if (m_videoClockResetRequested.exchange(false))
        m_startPts = -1.0;

    double nextPts = 0.0;
    if (!m_videoQueue.inspectFront([&nextPts](const VideoFrame& frame)
        { nextPts = frame.pts; }))
>>>>>>> private/main
        return;

    if (m_startPts < 0.0)
    {
<<<<<<< HEAD
        m_startPts      = frame.pts;
        m_startWallTime = std::chrono::steady_clock::now();
    }

    double frameDue = frame.pts - m_startPts;
=======
        m_startPts      = nextPts;
        m_startWallTime = std::chrono::steady_clock::now();
    }

    double frameDue = nextPts - m_startPts;
>>>>>>> private/main

    double syncTime;
    if (m_avSync.isClockSet())
    {
        syncTime = m_avSync.getAudioClock() - m_startPts;
    }
    else
    {
        auto now = std::chrono::steady_clock::now();
        std::chrono::duration<double> elapsed = now - m_startWallTime;
        syncTime = elapsed.count();
    }

<<<<<<< HEAD
    if (syncTime < frameDue - 0.002)
        return;

    m_videoQueue.tryPop(frame);

    if (syncTime > frameDue + 0.100)
        return;
=======
    // MOV edit lists and track timescales can produce large timestamp jumps.
    // Re-anchor a video frame that is far ahead of the audio clock so it does
    // not remain queued forever while audio continues.
    const double videoLead = frameDue - syncTime;
    if (videoLead > 0.5 ||
        (videoLead > 0.1 && m_videoQueue.size() >= 3))
    {
        std::cout << "[PlaybackEngine] Correcting video timestamp jump ("
                  << videoLead << "s, queue " << m_videoQueue.size()
                  << ")." << std::endl;
        m_startPts = nextPts - syncTime;
        frameDue = nextPts - m_startPts;
    }

    if (syncTime < frameDue - 0.002)
        return;

    VideoFrame frame;
    if (!m_videoQueue.tryPop(frame)) return;

    // If decoding or scheduling falls behind, discard stale frames in favor
    // of the newest frame that is already due. Dropping the only due frame
    // can leave audio playing with a permanently black picture.
    while (true)
    {
        double queuedPts = 0.0;
        if (!m_videoQueue.inspectFront([&queuedPts](const VideoFrame& queued)
            { queuedPts = queued.pts; }))
            break;
        if (syncTime < (queuedPts - m_startPts) - 0.002)
            break;

        VideoFrame newerFrame;
        if (!m_videoQueue.tryPop(newerFrame))
            break;
        frame = std::move(newerFrame);
    }
>>>>>>> private/main

    compositeSubtitles(frame.data.data(), frame.linesize, frame.width, frame.height, frame.pts);
    compositeBitmapSubtitle(frame.data.data(), frame.linesize, frame.width, frame.height, frame.pts);

    if (m_videoFrameCallback)
<<<<<<< HEAD
        m_videoFrameCallback(
            frame.data.data(),
            frame.width,
            frame.height,
            frame.linesize
        );
=======
    {
        m_videoFrameCallback(
            std::move(frame.data),
            frame.width,
            frame.height,
            frame.linesize,
            frame.displayAspectRatio,
            frame.displayRotationDegrees
        );
        m_renderedVideoFrameCount.fetch_add(1);
    }
>>>>>>> private/main
}

void PlaybackEngine::setVideoFrameCallback(VideoFrameCallback cb)
{
    m_videoFrameCallback = cb;
}

<<<<<<< HEAD
=======
void PlaybackEngine::setVideoOutputSize(int width, int height)
{
    m_videoOutputWidth.store(std::max(1, width));
    m_videoOutputHeight.store(std::max(1, height));
}

>>>>>>> private/main
bool   PlaybackEngine::isPlaying()   const { return m_running.load(); }
double PlaybackEngine::getDuration()  const { return m_duration;       }
double PlaybackEngine::getPosition()  const { return m_avSync.getAudioClock(); }
int    PlaybackEngine::getWidth()     const { return m_width;          }
int    PlaybackEngine::getHeight()    const { return m_height;         }
double PlaybackEngine::getFrameRate() const { return m_frameRate;      }
<<<<<<< HEAD
=======
PlaybackEngine::VideoDecodeMode PlaybackEngine::getVideoDecodeMode() const
{
    return m_videoDecodeMode.load();
}
uint64_t PlaybackEngine::getDecodedVideoFrameCount() const
{
    return m_decodedVideoFrameCount.load();
}
uint64_t PlaybackEngine::getRenderedVideoFrameCount() const
{
    return m_renderedVideoFrameCount.load();
}
int PlaybackEngine::getQueuedVideoFrameCount() const
{
    return m_videoQueue.size();
}
>>>>>>> private/main

}
