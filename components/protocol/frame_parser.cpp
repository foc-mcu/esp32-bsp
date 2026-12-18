#include "frame_parser.hpp"
FrameParser::FrameParser():state_(WAIT_HEAD),idx_(0){};
void FrameParser::reset(){
    state_=WAIT_HEAD;
    idx_=0;
}
bool FrameParser::check_sum(const uint8_t *frame)const{
    uint8_t sum=0;
    for (int i = FRAME_OFF_CH; i < FRAME_OFF_SUM; i++)
    {
        sum+=frame[i];
    }
    return sum==frame[FRAME_OFF_SUM];
}
bool FrameParser::parse_farme(const uint8_t*frame,FrameData*out)const{
    if(frame[FRAME_OFF_HEAD]!=FRAME_HEAD)return false;
    if(frame[FRAME_OFF_TAIL]!=FRAME_TAIL)return false;
    if(!check_sum(frame)) return false;
    uint8_t ch=frame[FRAME_OFF_CH];
    if(ch==0||ch>FRAME_CH_MAX) return false;
    out->ch_num=ch;
    for (uint8_t i = 0; i < ch; i++)
    {
        uint8_t low_byte=frame[FRAME_OFF_DATA+i*2];
        uint8_t high_byte=frame[FRAME_OFF_DATA+i*2+1];
        out->values[i]=(uint16_t)((high_byte<<8)|low_byte);
    }
    return true;
}
bool FrameParser::feed(uint8_t byte,FrameData*out){
    switch (state_)
    {
    case WAIT_HEAD:
        if (byte==FRAME_HEAD)
        {
            buf_[FRAME_OFF_HEAD]=byte;
            idx_=1;
            state_=READ_BODY;
        }
        
        break;
    case READ_BODY:
        buf_[idx_++]=byte;
        if (idx_>=FRAME_LEX-1)
        {
            state_=WAIT_TAIL;
        }
        break;
    case WAIT_TAIL:
        buf_[idx_]=byte;
        if (parse_farme(buf_,out))
        {
            reset();
            return true;
        }
        reset();
        if (byte==FRAME_HEAD)
        {
            buf_[FRAME_OFF_HEAD]=byte;
            idx_=1;
            state_=READ_BODY;
        }
        break;
        
    default:
        reset();
        break;
    }
    return false;
}
size_t FrameParser::feed(const uint8_t* data,size_t len,FrameData*out,size_t max_frames){
    size_t count=0;
    for (size_t i = 0; i < len&&count<max_frames; i++)
    {
        if (feed(data[i],&out[count]))
        {
            count++;
        }
        
    }
    return count;
}






