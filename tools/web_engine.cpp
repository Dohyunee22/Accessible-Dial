#include <emscripten.h>
#include "dial_logic.h"
#include "interface_state.h"
#include "white_ui_render.h"
#include "matrix_frame.h"
#include "matrix_extended.h"
#include "audio_feedback.h"
#include "matrix_context.h"

#define API EMSCRIPTEN_KEEPALIVE

static WhiteUI::Model model;
static WhiteUI::Renderer renderer;
static GFXcanvas16 lcd(240,240);
static DialLogic dial;
static MatrixContext::Context context;
static MatrixExt::LinkTracker tracker;
static uint8_t pixels[72]={};
static uint8_t settings[WhiteUI::Settings::Size]={};
static audio::Pattern sound;
static char info[256]={};

static const char* sensors[]={
    "OK","WAITING","I2C_ERROR",
    "NO_MAGNET","MAGNET_WEAK","MAGNET_STRONG",
    "MAGNET_INVALID","STALE","UNKNOWN"
};

extern "C" {

API void web_reset(){
    model=WhiteUI::Model{};
    renderer=WhiteUI::Renderer{};
    dial=DialLogic{};
    dial.sync(75);
    context=MatrixContext::Context{};
    tracker=MatrixExt::LinkTracker{};
    memset(pixels,0,sizeof(pixels));
    renderer.boot(lcd);
}

API void web_boot(){
    renderer=WhiteUI::Renderer{};
    renderer.boot(lcd);
}

API uint16_t* web_framebuffer(){
    return lcd.getBuffer();
}

API void web_snapshot(
    int state,int actual,int desired,
    int step,int health,uint32_t session,
    uint32_t now,int raw,uint32_t id,
    uint32_t age,int enabled
){
    WhiteUI::Snapshot s;

    s.state=state>=0&&state<=3
        ?WhiteUI::State(state)
        :WhiteUI::State::Unavailable;

    s.actual=actual;
    s.desired=desired;
    s.step=step;

    s.timestamped=true;
    s.producedAt=now;

    snprintf(s.boot,sizeof(s.boot),
             "%08x",unsigned(session));

    snprintf(s.sensor,sizeof(s.sensor),"%s",
             sensors[health>=0&&health<9?health:8]);

    s.raw=raw;
    s.ambientValid=raw>=0&&raw<=4095;
    s.sampleId=id;
    s.ambientAgeAtProduction=age;
    s.recommendationEnabled=enabled;
    s.classified=enabled&&s.ambientValid;
    s.dark=raw>=1350;

    if(s.classified){
        AmbientRecommendation a;
        a.observe(raw,now,id,0);
        s.recommendation=a.suggested(
            now,true,1350,false
        );
    }

    model.update(s,now);
}

API void web_action(int a,int arg,uint32_t now){
    if(a<0||a>15)return;
    model.action(
        {WhiteUI::Action(a),uint8_t(arg)},now
    );
}

API uint16_t* web_render(uint32_t now){
    model.tick(now);
    renderer.draw(lcd,model,now);
    return lcd.getBuffer();
}

API const char* web_info(){
    auto v=WhiteUI::makeView(model);

    snprintf(info,sizeof(info),"%s\n%s\n%s\n%s\n%s",
        v.frame.heading,v.frame.value,
        v.frame.subtitle,v.frame.detail,v.frame.footer);

    return info;
}

API int web_page(){
    return int(model.visiblePage());
}

API int web_ambient(){
    return model.current.ambientValid
        ?model.current.raw:-1;
}

API int web_history(){
    return model.history.count;
}

API int web_recommendation(){
    return model.current.recommendation;
}

API int web_move(int value,int step,int clicks){
    if(dial.step!=step)dial.profile(step);
    dial.value=value;
    return dial.move(clicks);
}

API int web_angle(int value,int step,double a){
    if(dial.step!=step)dial.profile(step);
    dial.value=value;
    int clicks=0;
    if(!dial.angle(a,clicks))return value;
    return dial.move(clicks);
}

API void web_dial_reset(int value){
    dial.sync(value);
}

API void web_context_request(
    int oldValue,int requested,uint32_t now
){
    MatrixContext::recordRequest(
        context,oldValue,requested,now
    );
}

API void web_context_confirm(int value,uint32_t now){
    MatrixContext::recordConfirmed(context,value,now);
}

API void web_context_cancel(){
    MatrixContext::clearTransient(context);
    context.recovered=false;
}

API void web_context_recover(uint32_t now){
    MatrixContext::markRecovered(context,now);
}

API void web_context_activity(uint32_t now){
    context.activityAt=now;
}

API int web_matrix(
    int base,int value,int online,int synced,
    int healthy,int bus,int fresh,int raw,
    int automatic,int simulation,int environment,
    uint32_t now
){
    if(base<0||base>=15)return -1;

    context.base=MatrixExt::Mode(base);
    context.value=value;
    context.online=online;
    context.synchronized=synced;
    context.sensorOK=healthy;
    context.busOK=bus;
    context.automatic=automatic;
    context.simulation=simulation;
    context.environment=environment;

    MatrixContext::tick(context,now);

    auto link=tracker.update(true,online&&synced,now);
    auto decision=MatrixContext::choose(context,now);

    if(!bus||decision.hold)return -1;

    if(decision.mode==MatrixExt::Mode::Bar){
        auto f=brightnessFrame(value);

        for(int y=0;y<8;y++)
            for(int x=0;x<9;x++)
                pixels[y*9+x]=f.pixels[y][x]?60:0;
    }else{
        auto f=MatrixExt::build(
            decision.mode,value,link,fresh,uint16_t(raw)
        );
        memcpy(pixels,f.pixels,72);
    }

    return int(decision.mode);
}

API uint8_t* web_pixels(){
    return pixels;
}

API int web_audio(int kind,int value){
    sound=kind==0?audio::changed():
          kind==1?audio::endpoint(value):
                  audio::exact(value);
    return sound.count;
}

API int web_note_hz(int i){
    return i>=0&&i<sound.count?sound.notes[i].hz:0;
}

API int web_note_ms(int i){
    return i>=0&&i<sound.count?sound.notes[i].duration:0;
}

API int web_allow_change(
    int enabled,int busy,int seen,uint32_t last,uint32_t now
){
    return audio::allowChange(enabled,busy,seen,last,now);
}

API uint8_t* web_settings(){
    model.settings.encode(settings);
    return settings;
}

API int web_restore(){
    return model.settings.decode(settings,sizeof(settings));
}

API int web_settings_size(){
    return sizeof(settings);
}

API void web_save_result(int ok,uint32_t now){
    model.saveRequested=false;
    model.message(
        ok?"SETTINGS SAVED":"SAVE FAILED",now
    );
}

API int web_selftest(){
    web_reset();

    int count=0;

    web_snapshot(2,75,75,1,0,1,100,2048,1,0,0);

    for(int theme=0;theme<3;theme++){
        web_action(4+theme,0,100);

        for(int page=0;page<13;page++){
            web_action(3,page,100);

            if(web_page()!=page)return -1;

            auto v=WhiteUI::makeView(model);
            if(!v.frame.heading[0]||!v.frame.footer[0])
                return -2;

            auto p=web_render(100);
            if(!p)return -3;

            bool nonuniform=false;

            for(int i=1;i<57600;i++){
                if(p[i]!=p[0]){
                    nonuniform=true;
                    break;
                }
            }

            if(!nonuniform)return -4;

            count++;
        }
    }

    for(int m=0;m<15;m++){
        for(int value=0;value<=100;value++){
            auto f=MatrixExt::build(
                MatrixExt::Mode(m),value,
                MatrixExt::Link::Ready,true,2048
            );

            for(int y=0;y<8;y++)
                for(int x=0;x<9;x++)
                    if(f.pixels[y][x]>60)return -5;

            count++;
        }
    }

    for(int v=0;v<=100;v++){
        if(audio::exact(v).count<=0)return -6;
        count++;
    }

    if(web_move(75,1,1)!=76)return -7;

    web_reset();
    return count+1;
}

}


// Browser presentation bridge only.
// The authoritative state remains WhiteUI::makeView().

extern "C" {

EMSCRIPTEN_KEEPALIVE
const int32_t* web_view_data(uint32_t now){

    static int32_t data[36]={};

    const auto v=WhiteUI::makeView(model);
    const auto& f=v.frame;

    data[0]=model.settings.theme;
    data[1]=int(v.glyph);
    data[2]=int(v.tone);
    data[3]=int(v.footerTone);
    data[4]=int(v.ringTone);
    data[5]=v.ring ? 1 : 0;
    data[6]=v.gauge;
    data[7]=v.bars;
    data[8]=f.large ? 1 : 0;
    data[9]=f.graph ? 1 : 0;

    int count=int(f.count);

    if(count<0)count=0;
    if(count>24)count=24;

    data[10]=count;

    data[11]=(
        model.blank(now) &&
        WhiteUI::sensorHealthy(model.current.sensor)
    ) ? 1 : 0;

    for(int i=0;i<24;++i){
        data[12+i]=i<count ? f.samples[i] : 0;
    }

    return data;
}

}
