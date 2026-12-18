#pragma once
#include <cstdint>
#include <cstddef>
#define FRAME_HEAD 0xAA
#define FRAME_TAIL 0x55
#define FRAME_LEX 8
#define FRAME_CH_MAX 4
#define FRAME_OFF_HEAD 0
#define FRAME_OFF_CH 1
#define FRAME_OFF_DATA 2
#define FRAME_OFF_RSV 4
#define FRAME_OFF_SUM 6
#define FRAME_OFF_TAIL 7
struct FrameData
{
    uint8_t ch_num;
    int16_t values[FRAME_CH_MAX];
};
class FrameParser
{
private:
    enum State{WAIT_HEAD,READ_BODY,WAIT_TAIL};
    State state_;
    uint8_t buf_[FRAME_LEX];
    uint8_t idx_;
    bool check_sum(const uint8_t*frame)const;
    bool parse_farme(const uint8_t*frame,FrameData*out)const;
public:
    FrameParser();
    bool feed(uint8_t byte,FrameData*out);
    size_t feed(const uint8_t* data,size_t len,FrameData*out,size_t max_frames);
    void reset();
};


