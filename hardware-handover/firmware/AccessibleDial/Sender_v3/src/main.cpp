#include <Arduino.h>
#include <esp_arduino_version.h>
#if ESP_ARDUINO_VERSION_MAJOR != 2
#error "Use Arduino-ESP32 2.x"
#endif
#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <esp_system.h>
#include <cstdlib>
#include <cstring>
#include <cerrno>
#include "config.h"
#include "dial_logic.h"
#include "angle_input.h"
#include "json_frame.h"
#include "sample_guard.h"
#include "interface_state.h"
#include "serial_frame.h"
#include "state_contract.h"
#ifndef DIAL_ROTARY_ONLY
#define DIAL_ROTARY_ONLY 0
#endif
#if DIAL_ROTARY_ONLY
#include "rotary_wire.h"
#ifndef DIAL_SONIC_UX
#define DIAL_SONIC_UX 0
#endif
#if DIAL_SONIC_UX
#include "sonic_wire.h"
#endif
#endif
#if DIAL_AS5600
#include <Wire.h>
#endif
#ifndef DIAL_LCD
#define DIAL_LCD 0
#endif
#if DIAL_LCD
#include <Adafruit_GC9A01A.h>
#endif
#if DIAL_ROTARY_ONLY && (!DIAL_LCD || !DIAL_AS5600)
#error "Rotary-only integration needs angle sensor and LCD"
#endif
#if (DIAL_AS5600 || DIAL_LCD) && !defined(CONFIG_IDF_TARGET_ESP32S3)
#error "Report sensor/display profile requires ESP32-S3"
#endif
#if DIAL_AS5600 || DIAL_LCD
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <freertos/queue.h>
#endif

// Motor-free transmitter. All feedback is a serial event, not physical force.
constexpr char SET[]="home/light/set", STATE[]="home/light/state";
constexpr char AVAIL[]="home/light/availability", ERROR_TOPIC[]="home/light/error";
constexpr char QUERY[]="home/light/query", SYNC[]="home/light/sync", FEEDBACK_TOPIC[]="home/light/feedback";
constexpr char AMBIENT_TOPIC[]="accessibledial/state/ambient";
AmbientRecommendation ambient;
int previewRecommendation=0; uint32_t previewAt=0;
char receiverBoot[9]={};uint32_t receiverRevision=0;
char receiverAppliedSource[24]={};uint32_t receiverAppliedSeq=0;
int endpointQueued=-1;
uint32_t lastSetTx=0; bool sentSet=false;
WiFiClient transport;
PubSubClient mqtt(transport);
DialLogic dial; // dial.value is desired value; actual is last reported value.
char source[24],clientId[32];
uint32_t seq=0,pendingSeq=0,querySeq=0,sentAt=0,queryAt=0,lastQuery=0,lastFresh=0;
uint32_t lastWifi=0,lastMqtt=0;
int actual=0,inFlight=0;
bool actualKnown=false;
ReportHardware::SensorHealth sensorHealth=ReportHardware::SensorHealth::Waiting;
bool pending=false,queryPending=false,online=false,synced=false,usable=true;
const bool simulated=WIFI_SSID[0]=='\0';
SerialFrame<80> serialFrame;

void feedback(const char* event){Serial.printf("EVENT %s\n",event);}
#if defined(DIAL_STUDIO_UX) && DIAL_STUDIO_UX
void studioLinkLost();
#if defined(DIAL_HANDOVER_UX) && DIAL_HANDOVER_UX
void resetHandoverOutputs();
#endif
void studioComplete(int v);
#endif
void invalidate(const char* why){
#if defined(DIAL_STUDIO_UX) && DIAL_STUDIO_UX
 studioLinkLost();
#if defined(DIAL_HANDOVER_UX) && DIAL_HANDOVER_UX
 resetHandoverOutputs();
#endif
#endif
 if(why)feedback(why);
 pending=false;queryPending=false;synced=false;actualKnown=false;endpointQueued=-1;dial.sync(actual);ambient.clear();previewRecommendation=0;
 receiverBoot[0]=0;receiverRevision=0;receiverAppliedSource[0]=0;receiverAppliedSeq=0;
 lastQuery=millis()-1000UL;
}
void disconnected(){if(online||synced||pending||queryPending)invalidate("LINK_LOST");online=false;}
bool ready(){return simulated||(usable&&mqtt.connected()&&online&&synced);}
#if DIAL_LCD

#include "white_ui_core.h"
#include "white_ui_render.h"
#include <Preferences.h>

using DisplaySnapshot = WhiteUI::Snapshot;

QueueHandle_t displayQueue=nullptr;
QueueHandle_t uiQueue=nullptr;
#if DIAL_ROTARY_ONLY
#include "rotary_ui.h"
#if DIAL_ADAPTIVE_UX
#include "adaptive_session.h"
Adaptive::Focus focus;
Adaptive::AmbientWatch watch;
Adaptive::Alerts alerts;
#if DIAL_CONTEXT_UX
#include "context_services.h"
ContextServices::Preferences contextPrefs;
ContextServices::Stopwatch stopwatch;
bool contextFresh(uint32_t now){
 const uint32_t age=now-ambient.received;
 return !simulated&&online&&synced&&AMBIENT_RECOMMENDATION_ENABLED&&ambient.valid&&ambient.seen&&WhiteUI::adcOK(ambient.raw)&&ambient.ageAtSend<=1000u&&age<=2500u-ambient.ageAtSend;
}
int contextBand(uint32_t now){return ContextServices::classify(contextFresh(now),ambient.raw,AMBIENT_DARK_THRESHOLD,AMBIENT_LOW_IS_DARK);}

#endif
#endif
#include <type_traits>
static_assert(std::is_trivially_copyable<WhiteUI::Model>::value,"Model mailbox must be copyable");
WhiteUI::Model rotaryModel;
RotaryUI::Controller rotary;
#if DIAL_HANDOVER_UX
#include "handover_state.h"
Handover::Outputs receiverOutputs;
Handover::Observation lastObservation;
void resetHandoverOutputs(){receiverOutputs.clear();lastObservation=Handover::Observation{};}
void updateHandoverOutputs(const StaticJsonDocument<768>& doc){
 receiverOutputs.update(doc["matrix_ok"].is<bool>()&&doc["audio_ok"].is<bool>()&&doc["ambient_enabled"].is<bool>(),doc["matrix_ok"].as<bool>(),doc["audio_ok"].as<bool>(),doc["ambient_enabled"].as<bool>());
}
#endif
#if DIAL_STUDIO_UX
#include "studio_services.h"
void sonicEvent(Sonic::Cue cue);
Studio::Journal studioJournal;
Studio::DNA studioDNA;
Studio::Sculpture studioArt;
Studio::Pause studioPause;
#if DIAL_TIME_PAGES
#include "time_session.h"
TimeUI::Session timeSession;
#endif
bool studioQuiet=false,studioRestoreCue=false;
#if defined(DIAL_FEATURES_UX) && DIAL_FEATURES_UX
#include "quiet_policy.h"
bool studioAudio=true;
int policyLast=-1;uint32_t policyAt=0;
void syncQuietPolicy();
#endif
Studio::Profile studioProfile(){
 Studio::Profile p;p.brightness=actual;p.step=dial.step;p.theme=rotaryModel.settings.theme;p.large=rotaryModel.settings.large;p.autoHome=rotaryModel.settings.autoHome;p.idle=rotaryModel.settings.idle;p.adaptive=studioDNA.enabled;p.quiet=studioQuiet;
#if defined(DIAL_FEATURES_UX) && DIAL_FEATURES_UX
 p.audio=studioAudio;
#endif
 for(int i=0;i<3;i++)p.favorites[i]=rotaryModel.settings.favorites[i];
 p.ambient=contextBand(millis())>=0?ambient.raw:-1;return p;
}
void studioLinkLost(){
#if defined(DIAL_FEATURES_UX) && DIAL_FEATURES_UX
 policyLast=-1;
#endif
 studioJournal.resetLink();studioDNA.reset();studioArt.stop();studioRestoreCue=false;rotary.cancel();}
void studioComplete(int v){
 if(!studioJournal.active)return;
 if(sensorHealth!=ReportHardware::SensorHealth::Healthy){studioJournal.abort();rotaryModel.message("RESTORE UNCERTAIN",millis());return;}
 Studio::Profile p;
 if(!studioJournal.complete(v,millis(),p)){rotaryModel.message("RESTORE UNCERTAIN",millis());return;}
 rotaryModel.settings.theme=p.theme;rotaryModel.settings.large=p.large;rotaryModel.settings.autoHome=p.autoHome;rotaryModel.settings.idle=p.idle;
 dial.profile(p.step);studioDNA.enabled=p.adaptive;studioDNA.reset();studioQuiet=p.quiet;
#if defined(DIAL_FEATURES_UX) && DIAL_FEATURES_UX
 studioAudio=p.audio;
#endif
 for(int i=0;i<3;i++)rotaryModel.settings.favorites[i]=p.favorites[i];
 rotaryModel.message(simulated?"SIMULATED RESTORE":"PROFILE RESTORED",millis());
 studioJournal.observe(studioProfile());
 studioRestoreCue=true;
}
#endif
Preferences rotaryPrefs;
bool rotaryStorage=false,rotarySaved=false,rotaryWriteSeen=false;
uint8_t rotaryPersisted[WhiteUI::Settings::Size]={};
uint32_t rotaryWriteAt=0;
void applyRotary(RotaryUI::Result result);
void rotateBrightness(int clicks);
void rotaryDisplayTask(void*){
 Adafruit_GC9A01A lcd(ReportHardware::LCD_CS,ReportHardware::LCD_DC,ReportHardware::LCD_MOSI,ReportHardware::LCD_SCK,ReportHardware::LCD_RST);
 lcd.begin();lcd.setRotation(0);lcd.setTextWrap(false);
 WhiteUI::Renderer renderer;renderer.boot(lcd);
 WhiteUI::Model copy;uint32_t start=millis();bool seen=false;
 for(;;){
  if(xQueueReceive(displayQueue,&copy,pdMS_TO_TICKS(100))==pdTRUE)seen=true;
  uint32_t now=millis();copy.tick(now);
  // A stalled producer must not leave a stale confirmed screen visible.
  if(seen&&(uint32_t(now-start)>=900u||copy.current.state==WhiteUI::State::Unavailable))renderer.draw(lcd,copy,now);
  vTaskDelay(pdMS_TO_TICKS(10));
 }
}
void rotarySave(uint32_t now){
 if(!rotaryModel.saveRequested)return;
 rotaryModel.saveRequested=false;uint8_t b[WhiteUI::Settings::Size]={};rotaryModel.settings.encode(b);
 if(rotarySaved&&!memcmp(b,rotaryPersisted,sizeof(b))){rotaryModel.message("ALREADY SAVED",now);return;}
 if(rotaryWriteSeen&&uint32_t(now-rotaryWriteAt)<2000u){rotaryModel.message("SAVE LATER",now);return;}
 rotaryWriteSeen=true;rotaryWriteAt=now;
 if(rotaryStorage&&rotaryPrefs.putBytes("settings",b,sizeof(b))==sizeof(b)){memcpy(rotaryPersisted,b,sizeof(b));rotarySaved=true;rotaryModel.message("SETTINGS SAVED",now);}
 else rotaryModel.message("SAVE FAILED",now);
}
#endif

bool whiteUiCommand(const char* s) {

    if (strncmp(s,"ui ",3)!=0) return false;

    using A=WhiteUI::Action;

    const char* c=s+3;

    WhiteUI::Request r={A::Home,0};

    if (!strcmp(c,"next")) r.action=A::Next;
    else if (!strcmp(c,"prev")) r.action=A::Previous;
    else if (!strcmp(c,"home")) r.action=A::Home;
    else if (!strcmp(c,"white")) r.action=A::White;
    else if (!strcmp(c,"dark")) r.action=A::Dark;
    else if (!strcmp(c,"contrast")) r.action=A::Contrast;
    else if (!strcmp(c,"large")) r.action=A::Large;
    else if (!strcmp(c,"auto")) r.action=A::AutoHome;
    else if (!strcmp(c,"idle")) r.action=A::Idle;
    else if (!strcmp(c,"wake")) r.action=A::Wake;
    else if (!strcmp(c,"save")) r.action=A::Save;
    else if (!strcmp(c,"reset")) r.action=A::Reset;
    else if (!strcmp(c,"clearstats")) r.action=A::ClearStats;

    else if (
        strlen(c)==5 &&
        !strncmp(c,"fav ",4) &&
        c[4]>='1' && c[4]<='3'
    ) {

        r.action=A::Favorite;
        r.argument=uint8_t(c[4]-'1');

    } else if (
        strlen(c)==9 &&
        !strncmp(c,"capture ",8) &&
        c[8]>='1' && c[8]<='3'
    ) {

        r.action=A::Capture;
        r.argument=uint8_t(c[8]-'1');

    } else if (!strncmp(c,"page ",5)) {

        const char* names[]={
            "light","environment","trend","control",
            "suggestion","network","sensor",
            "accessibility","favorites","activity",
            "performance","system","guide"
#if DIAL_TIME_PAGES
            ,"timer","stopwatch"
#endif
#if DIAL_BLOCKS_GAME
            ,"blocks"
#endif
        };

        bool found=false;

        for (unsigned i=0;
             i<unsigned(WhiteUI::Page::Count);
             ++i) {

            if (!strcmp(c+5,names[i])) {

                r.action=A::Select;
                r.argument=uint8_t(i);

                found=true;
                break;
            }
        }

        if (!found) {
            Serial.println("INVALID UI PAGE");
            return true;
        }

    } else {

        Serial.println(
            "UI: next prev home white dark contrast "
            "large auto idle wake save reset "
            "fav 1..3 capture 1..3 clearstats "
            "page <name>"
        );

        return true;
    }

    if (!displayQueue || !uiQueue ||
        xQueueSend(uiQueue,&r,0)!=pdTRUE) {

        Serial.println("UI REQUEST NOT QUEUED");

    } else {

        Serial.println("UI REQUEST QUEUED");
    }

    return true;
}

void displayTask(void*) {

    Adafruit_GC9A01A lcd(
        ReportHardware::LCD_CS,
        ReportHardware::LCD_DC,
        ReportHardware::LCD_MOSI,
        ReportHardware::LCD_SCK,
        ReportHardware::LCD_RST
    );

    lcd.begin();
    lcd.setRotation(0);
    lcd.setTextWrap(false);

    WhiteUI::Model model;
    WhiteUI::Renderer renderer;

    const uint32_t bootAt=millis();

    renderer.boot(lcd);

    bool bootVisible=true;

    Preferences prefs;

    bool storage=prefs.begin("ad-white",false);

    uint8_t persisted[WhiteUI::Settings::Size]={};

    bool saved=false;

    if (storage &&
        prefs.getBytesLength("settings")
        == sizeof(persisted)) {

        if (prefs.getBytes(
                "settings",persisted,
                sizeof(persisted)
            )==sizeof(persisted)) {

            saved=model.settings.decode(
                persisted,sizeof(persisted)
            );
        }
    }

    bool writeSeen=false;
    uint32_t lastWrite=0;

    model.lastInput=millis();

    DisplaySnapshot next;

    for (;;) {

        const bool got=
            xQueueReceive(
                displayQueue,&next,
                pdMS_TO_TICKS(100)
            )==pdTRUE;

        const uint32_t now=millis();

        model.tick(now);

        if (got) model.update(next,now);

        WhiteUI::Request request;

        for (int i=0;i<4 && uiQueue;++i) {

            if (xQueueReceive(
                    uiQueue,&request,0
                )!=pdTRUE) {

                break;
            }

            model.action(request,now);
        }

        // Explicit and rate-limited flash writes.
        if (model.saveRequested) {

            model.saveRequested=false;

            uint8_t bytes[WhiteUI::Settings::Size]={};

            model.settings.encode(bytes);

            if (saved &&
                !memcmp(bytes,persisted,sizeof(bytes))) {

                model.message("ALREADY SAVED",now);

            } else if (
                writeSeen &&
                uint32_t(now-lastWrite)<2000u
            ) {

                model.message("SAVE LATER",now);

            } else if (!storage) {

                model.message("SAVE FAILED",now);

            } else {

                writeSeen=true;
                lastWrite=now;

                if (prefs.putBytes(
                        "settings",bytes,sizeof(bytes)
                    )==sizeof(bytes)) {

                    memcpy(persisted,bytes,sizeof(bytes));

                    saved=true;

                    model.message("SETTINGS SAVED",now);

                } else {

                    model.message("SAVE FAILED",now);
                }
            }
        }

        // No blocking boot animation.
        // Pending or unavailable snapshots take priority.
        if (bootVisible) {

            bool important=
                model.seen &&
                (model.current.state==
                    WhiteUI::State::Unavailable ||
                 model.current.state==
                    WhiteUI::State::Pending);

            if (important ||
                uint32_t(now-bootAt)>=900u) {

                bootVisible=false;
            }
        }

        if (!bootVisible) {
            const uint32_t drawNow = millis();

            model.tick(drawNow);

            renderer.draw(lcd,model,drawNow);
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

void serviceDisplay(bool force = false) {

    if (!displayQueue) return;

    static uint32_t last=0;

    const uint32_t now=millis();

    if (!force && uint32_t(now-last)<200u) return;

    last=now;

    DisplaySnapshot s;

    s.timestamped = true;
    s.producedAt = now;

    s.recommendationEnabled =
        AMBIENT_RECOMMENDATION_ENABLED;

    const auto state=interfaceState(
        simulated,ready(),pending,
        queryPending,dial.value,actual
    );

    switch (state) {

    case InterfaceState::Confirmed:
        s.state=WhiteUI::State::Confirmed;
        break;

    case InterfaceState::Pending:
        s.state=WhiteUI::State::Pending;
        break;

    case InterfaceState::Simulation:
        s.state=WhiteUI::State::Simulation;
        break;

    default:
        s.state=WhiteUI::State::Unavailable;
        break;
    }

    s.desired=dial.value;

    s.actual=(actualKnown||simulated)
        ? actual : -1;

    s.step=dial.step;

    s.recommendation=ambient.suggested(
        now,
        AMBIENT_RECOMMENDATION_ENABLED,
        AMBIENT_DARK_THRESHOLD,
        AMBIENT_LOW_IS_DARK
    );

    // Display-only freshness guard.
    const uint32_t age=now-ambient.received;

    s.ambientValid=
        !simulated &&
        online && synced &&
        ambient.valid &&
        ambient.seen &&
        WhiteUI::adcOK(ambient.raw) &&
        ambient.ageAtSend<=1000u &&
        age<=2500u-ambient.ageAtSend;

    if (s.ambientValid) {

        s.raw=ambient.raw;
        s.sampleId=ambient.sampled;

        s.ambientAgeAtProduction =
            age + ambient.ageAtSend;

        s.classified=
            AMBIENT_RECOMMENDATION_ENABLED;

        s.dark=
            AMBIENT_LOW_IS_DARK
            ? ambient.raw<AMBIENT_DARK_THRESHOLD
            : ambient.raw>=AMBIENT_DARK_THRESHOLD;

    } else {

        s.recommendation=0;
    }

    snprintf(
        s.sensor,sizeof(s.sensor),"%s",
        ReportHardware::healthName(sensorHealth)
    );

    snprintf(
        s.boot,sizeof(s.boot),"%s",
        receiverBoot
    );

#if DIAL_ROTARY_ONLY
    rotaryModel.tick(now);rotaryModel.update(s,now);
#if !DIAL_STUDIO_UX
    xQueueOverwrite(displayQueue,&rotaryModel);
#endif
#else
    xQueueOverwrite(displayQueue,&s);
#endif
}

#endif
void printInterface(){
 auto state=interfaceState(simulated,ready(),pending,queryPending,dial.value,actual);
 int recommendation=ambient.suggested(millis(),AMBIENT_RECOMMENDATION_ENABLED,AMBIENT_DARK_THRESHOLD,AMBIENT_LOW_IS_DARK);
 Serial.printf("UI state=%s target=light desired=%d last_applied=%d profile_step=%d recommendation=%d sensor=%s\n",interfaceStateName(state),dial.value,(actualKnown||simulated)?actual:-1,dial.step,recommendation,ReportHardware::healthName(sensorHealth));
}
bool sendRequest(const char* topic,uint32_t id,int value,const char* cue="endpoint"){
 StaticJsonDocument<192> doc;doc["seq"]=id;doc["source"]=source;
 if(value>=0){doc["value"]=value;if(!simulated)doc["boot"]=receiverBoot;}
 if(!strcmp(topic,FEEDBACK_TOPIC))doc["event"]=cue;
 char out[192];size_t n=serializeJson(doc,out,sizeof(out));
 Serial.printf("%s %s %s\n",simulated?"SIM_TX":"TX",topic,out);
 return !doc.overflowed() && n<sizeof(out) && (simulated||mqtt.publish(topic,reinterpret_cast<const uint8_t*>(out),n,false));
}
#if defined(DIAL_FEATURES_UX) && DIAL_FEATURES_UX
void syncQuietPolicy(){
 if(simulated||!ready()||queryPending||!actualKnown)return;
 uint32_t now=millis();auto mode=QuietPolicy::select(studioAudio,studioQuiet,focus.running,rotaryModel.blank(now));
 if(policyLast==int(mode)&&uint32_t(now-policyAt)<1000u)return;
 if(sendRequest(FEEDBACK_TOPIC,++seq,int(QuietPolicy::encode(mode)),"sonic")){policyLast=int(mode);policyAt=now;}
}
#endif
void dispatch(){
 if(!ready()||pending||queryPending)return;
#if defined(DIAL_FEATURES_UX) && DIAL_FEATURES_UX
 syncQuietPolicy();
#endif
 if(dial.value==actual){
  if(endpointQueued==actual){endpointQueued=-1;if(!sendRequest(FEEDBACK_TOPIC,++seq,actual))feedback("ENDPOINT_TX_FAILED");}
  else endpointQueued=-1;
  return;
 }
 if(!simulated&&sentSet&&uint32_t(millis()-lastSetTx)<40u)return;
 lastSetTx=millis();sentSet=true;
 pendingSeq=++seq;inFlight=dial.value;pending=true;sentAt=millis();
 if(!sendRequest(SET,pendingSeq,inFlight)){invalidate("PUBLISH_FAILED");return;}
 if(simulated){actual=inFlight;pending=false;
#if DIAL_STUDIO_UX
 studioComplete(actual);
#endif
#if DIAL_CONTEXT_UX
 if(!strcmp(rotaryModel.notice,"BRIGHTNESS REQUEST")||!strcmp(rotaryModel.notice,"PRESET REQUEST"))rotaryModel.message("SIMULATED APPLIED",millis());
#endif
 feedback("SIM_APPLIED");Serial.printf("actual=%d\n",actual);}
}
void query(){
 querySeq=++seq;queryPending=true;queryAt=lastQuery=millis();
 if(!sendRequest(QUERY,querySeq,-1)){invalidate("QUERY_FAILED");lastQuery=millis();}
}
void onMessage(char* topic,byte* data,unsigned len){
 if(!strcmp(topic,AVAIL)){
  bool next=len==6&&!memcmp(data,"online",6);
  if(!next){online=false;invalidate("RECEIVER_OFFLINE");}
  else if(!online){online=true;invalidate("RECEIVER_ONLINE_SYNC_REQUIRED");}
  return;
 }
 if(len==0||len>512||!singleJsonObject(reinterpret_cast<const char*>(data),len))return;
 StaticJsonDocument<768> doc;
 if(deserializeJson(doc,data,len)||!doc.is<JsonObject>())return;
 if(!strcmp(topic,AMBIENT_TOPIC)){
  const char* token=doc["boot"].as<const char*>();
  if(online&&synced&&token&&doc["boot"].as<JsonString>().size()==8&&!strcmp(token,receiverBoot)&&
     doc["raw"].is<int>()&&!doc["raw"].is<bool>()&&doc["uptime_ms"].is<uint32_t>()&&!doc["uptime_ms"].is<bool>()&&
     doc["age_ms"].is<uint32_t>()&&!doc["age_ms"].is<bool>()){
   ambient.observe(doc["raw"].as<int>(),millis(),doc["uptime_ms"].as<uint32_t>(),doc["age_ms"].as<uint32_t>());
  }
  return;
 }
 const char* status=doc["status"]|"";const char* who=doc["request_source"]|"";
 if(doc["status"].as<JsonString>().size()!=strlen(status)||doc["request_source"].as<JsonString>().size()!=strlen(who))return;
 if(!doc["seq"].is<uint32_t>()||doc["seq"].is<bool>())return;
 bool identity=!strcmp(who,source);
 uint32_t id=doc["seq"].as<uint32_t>();
 if(!strcmp(topic,ERROR_TOPIC)){
  if(identity&&!strcmp(status,"rejected")&&((pending&&id==pendingSeq)||(queryPending&&id==querySeq)))invalidate("REJECTED_SYNC_REQUIRED");
  return;
 }
 if(!validIdentityText(who,doc["request_source"].as<JsonString>().size()))return;
 if(doc["source"].as<JsonString>().size()!=5||strcmp(doc["source"]|"","light")||!doc["value"].is<int>()||doc["value"].is<bool>())return;
 int v=doc["value"].as<int>();if(v<0||v>100||!doc["duty"].is<int>()||doc["duty"].is<bool>()||doc["duty"].as<int>()!=(v*255+50)/100)return;
 const char* boot=doc["boot"].as<const char*>();
 if(!validBootText(boot,doc["boot"].as<JsonString>().size())||!doc["revision"].is<uint32_t>()||doc["revision"].is<bool>())return;
 uint32_t revision=doc["revision"].as<uint32_t>();
 if(!strcmp(topic,SYNC)){
  if(!online||!queryPending||!identity||id!=querySeq||strcmp(status,"synced"))return;
  if(uint32_t(millis()-queryAt)>=2500){invalidate("LATE_SYNC");return;}
  const char* appliedSource=doc["applied_source"].as<const char*>();
  if(!validIdentityText(appliedSource,doc["applied_source"].as<JsonString>().size())||!doc["applied_seq"].is<uint32_t>()||doc["applied_seq"].is<bool>())return;
  const uint32_t appliedSeq=doc["applied_seq"].as<uint32_t>();
  bool sameBoot=synced&&!strcmp(receiverBoot,boot);
  if(sameBoot&&!consistentAppliedSync(revision,receiverRevision,v,actual,appliedSeq,receiverAppliedSeq,appliedSource,receiverAppliedSource)){invalidate("STALE_SYNC");return;}
  // Healthy refresh: preserve partial travel and buffered desired value if actual unchanged.
  dial.observe(actual,v,sameBoot);
  if(!sameBoot){ambient.clear();previewRecommendation=0;}
  if(!sameBoot||v!=actual)endpointQueued=-1;
  queryPending=false;actual=v;actualKnown=true;synced=true;lastFresh=millis();
  snprintf(receiverBoot,sizeof(receiverBoot),"%s",boot);receiverRevision=revision;
  snprintf(receiverAppliedSource,sizeof(receiverAppliedSource),"%s",appliedSource);receiverAppliedSeq=appliedSeq;
  #if DIAL_HANDOVER_UX
  updateHandoverOutputs(doc);
#endif
  feedback("SYNCED");Serial.printf("actual=%d\n",actual);return;
 }
 if(strcmp(topic,STATE)||strcmp(status,"applied")||!synced||!online)return;
 if(strcmp(receiverBoot,boot)){invalidate("RECEIVER_REBOOT_SYNC_REQUIRED");return;}
 const auto order=revisionOrder(revision,receiverRevision);
 if(order==RevisionOrder::Same){
  // Same revision must identify the same applied command, not merely the same value.
  if(!consistentAppliedSync(revision,receiverRevision,v,actual,id,receiverAppliedSeq,who,receiverAppliedSource))invalidate("STALE_SYNC");
  return;
 }
 if(order!=RevisionOrder::Newer)return;
 receiverRevision=revision;
#if DIAL_HANDOVER_UX
 updateHandoverOutputs(doc);
#endif
 snprintf(receiverAppliedSource,sizeof(receiverAppliedSource),"%s",who);receiverAppliedSeq=id;
 // STATE may be retained; only a matching query refreshes liveness.

 if(pending){
  if(identity&&id==pendingSeq){
   if(uint32_t(millis()-sentAt)>=2500){invalidate("LATE_ACK");return;}
   if(v!=inFlight){invalidate("ACK_VALUE_MISMATCH");return;}
   actual=v;pending=false;
#if DIAL_STUDIO_UX
   studioComplete(v);
#endif
#if DIAL_CONTEXT_UX
   if(v==dial.value&&(!strcmp(rotaryModel.notice,"BRIGHTNESS REQUEST")||!strcmp(rotaryModel.notice,"PRESET REQUEST")))rotaryModel.message("BRIGHTNESS APPLIED",millis());
#endif
   feedback("ACK_APPLIED");Serial.printf("ACK_RTT seq=%lu ms=%lu\n",(unsigned long)id,(unsigned long)uint32_t(millis()-sentAt));Serial.printf("actual=%d seq=%lu\n",v,(unsigned long)id);
  }
  else { invalidate("CONCURRENT_STATE_SYNC_REQUIRED"); }
  // Another request changed state; do not continue from an uncertain base.
  return;
 }
 if(v!=actual){actual=v;dial.sync(v);endpointQueued=-1;Serial.printf("EXTERNAL_STATE actual=%d\n",v);}
}
void network(){
 if(simulated||!usable)return;
 uint32_t now=millis();
 if(WiFi.status()!=WL_CONNECTED){transport.stop();disconnected();if(now-lastWifi>=10000){lastWifi=now;WiFi.reconnect();}return;}
 if(!mqtt.connected()){
  disconnected();if(now-lastMqtt<3000)return;lastMqtt=now;
  bool ok=MQTT_USER[0]?mqtt.connect(clientId,MQTT_USER,MQTT_PASSWORD):mqtt.connect(clientId);
  if(ok){if(!mqtt.subscribe(STATE,0)||!mqtt.subscribe(AVAIL,0)||!mqtt.subscribe(ERROR_TOPIC,0)||!mqtt.subscribe(SYNC,0)||!mqtt.subscribe(AMBIENT_TOPIC,0)){transport.stop();feedback("SUBSCRIBE_FAILED");return;}}
  else {Serial.printf("MQTT state=%d\n",mqtt.state());return;}
 }
 if(!mqtt.loop()){transport.stop();disconnected();return;}
 now=millis();
 if(pending&&now-sentAt>=2500)invalidate("ACK_TIMEOUT_SYNC_REQUIRED");
 if(queryPending&&now-queryAt>=2500)invalidate("SYNC_TIMEOUT");
 // Routine verification does NOT clear angle accumulation. New commands wait for its response.
 if(online&&!pending&&!queryPending&&now-lastQuery>=1000&&(!synced||now-lastFresh>=10000)){
#if DIAL_HANDOVER_UX
  const bool menuActive=rotary.armed||rotary.editing||studioArt.active;
  if(!synced||!menuActive||uint32_t(now-lastFresh)>=15000u)query();
#else
  query();
#endif
 }
 // Dispatch after consuming sensor samples in loop().
}
void rotateBrightness(int clicks){
 if(!ready()){feedback("NOT_READY");return;}if(!clicks)return;
 int next=dial.move(clicks);
 if(next==dial.value){feedback("ENDPOINT");endpointQueued=next;return;}
 endpointQueued=-1;dial.value=next;
 if((next==100&&dial.residual>0)||(next==0&&dial.residual<0))dial.residual=0;
 feedback("VALUE_CHANGED");
 if(pending)feedback("QUEUED_LATEST");
}
#if DIAL_ROTARY_ONLY
#if DIAL_SONIC_UX
Sonic::Rate navRate;
bool sonicMayPlay=false;
void sonicEvent(Sonic::Cue cue){
 if(simulated||!ready()||queryPending||!actualKnown)return;
#if DIAL_HANDOVER_UX
 if(!receiverOutputs.known||!receiverOutputs.audio)return;
#endif
#if defined(DIAL_FEATURES_UX) && DIAL_FEATURES_UX
 syncQuietPolicy();
 if(!studioAudio&&cue!=Sonic::Cue::Stop)return;
#endif
#if DIAL_STUDIO_UX
 if((Sonic::transient(cue)||cue==Sonic::Cue::Enter)&&(studioQuiet||focus.running||rotaryModel.blank(millis())))return;
 if(cue>=Sonic::Cue::Note0&&cue<=Sonic::Cue::Note7&&!navRate.allow(millis(),100u))return;
#endif
 if(Sonic::transient(cue)&&!navRate.allow(millis(),
#if DIAL_STUDIO_UX
 Studio::navigationInterval(focus.running)
#else
 100u
#endif
 ))return;
 if(sendRequest(FEEDBACK_TOPIC,++seq,int(cue),"sonic")){
  #if DIAL_ADAPTIVE_UX
  if(cue==Sonic::Cue::Secret)sonicMayPlay=true;
#else
  if(cue==Sonic::Cue::Trout)sonicMayPlay=true;
#endif
  else if(cue==Sonic::Cue::Stop)sonicMayPlay=false;
 }
}
void stopDecorative(){if(sonicMayPlay){sonicEvent(Sonic::Cue::Stop);sonicMayPlay=false;}}
#endif
#if DIAL_STUDIO_UX
void studioAction(int action,uint32_t now){
 using namespace Studio;
 if(studioJournal.active)return;
 switch(action){
 case 0:studioDNA.enabled=!studioDNA.enabled;studioDNA.reset();rotaryModel.message(studioDNA.enabled?"DIAL DNA ON":"DIAL DNA OFF",now);break;
 case 1:rotaryModel.message(studioDNA.enabled?"DIAL DNA ON":"DIAL DNA OFF",now);return;
 case 2:studioQuiet=!studioQuiet;rotaryModel.message(studioQuiet?"QUIET MODE ON":"QUIET MODE OFF",now);break;
 case 3:case 5:if(!studioJournal.store(action==3?0:1,studioProfile())){rotaryModel.message("CAPSULE NOT STORED",now);sonicEvent(Sonic::Cue::Warning);return;}rotaryModel.message("CAPSULE STORED",now);break;
 case 4:case 6:case 7:{
  int slot=action==4?0:action==6?1:2;
  if(!studioJournal.begin(slot,studioProfile(),now)){rotaryModel.message("NO SAVED PROFILE",now);sonicEvent(Sonic::Cue::Warning);return;}
  endpointQueued=-1;
  int v=studioJournal.target.brightness;
  if(v==actual){studioComplete(v);}else{dial.sync(v);rotaryModel.message("RESTORE REQUEST",now);}return;
 }
 case 8:if(rhythm(rotaryModel.history,contextBand(now)>=0)<0){rotaryModel.message("WAIT FOR SENSOR",now);sonicEvent(Sonic::Cue::Warning);}else rotaryModel.message("AMBIENT RHYTHM",now);return;
 case 9:rotaryModel.message("INTERACTION RHYTHM",now);return;
 case 10:stopwatch=ContextServices::Stopwatch{};rotaryModel.message("STOPWATCH RESET",now);break;
 case 11:
#if DIAL_HANDOVER_UX
 if(simulated||!receiverOutputs.known||!receiverOutputs.audio||!studioAudio){rotaryModel.message(receiverOutputs.audioStatus(simulated,studioAudio),now);return;}
#endif
 studioArt.start(now);rotaryModel.message("ROTATE TO PLAY",now);sonicEvent(Sonic::Cue::Note0);return;
 case 12:
#if DIAL_HANDOVER_UX
 if(simulated||!receiverOutputs.known||!receiverOutputs.audio||!studioAudio){rotaryModel.message(receiverOutputs.audioStatus(simulated,studioAudio),now);return;}
#endif
 sonicEvent(Sonic::Cue::Trout);rotaryModel.message("SIGNATURE REQUEST",now);return;
 case 13:rotary.cancel();rotaryModel.action({WhiteUI::Action::Home,0},now);rotary.target=WhiteUI::Page::Light;rotary.armed=true;rotary.at=now;rotaryModel.message("STOP TO ENTER",now);return;
 case 14:
#if DIAL_TIME_PAGES
 if(!stopwatch.running&&timeSession.resume(focus,studioPause,now)){alerts.clear(Adaptive::Alerts::FocusDone);rotaryModel.message("TIMER RESUMED",now);break;}
#endif
 if(!studioPause.toggle(focus,now)){rotaryModel.message("NO RUNNING FOCUS",now);sonicEvent(Sonic::Cue::Warning);return;}rotaryModel.message(studioPause.paused()?"FOCUS PAUSED":"FOCUS RESUMED",now);break;
#if defined(DIAL_FEATURES_UX) && DIAL_FEATURES_UX
 case 17:studioAudio=!studioAudio;syncQuietPolicy();
#if DIAL_HANDOVER_UX
 rotaryModel.message(receiverOutputs.audioStatus(simulated,studioAudio),now);
#else
 rotaryModel.message(studioAudio?"AUDIO ON":"AUDIO OFF",now);
#endif
 return;
#endif
 case 15:case 16:{int v=echo(studioJournal.candidate(action-15),ambient.raw,contextBand(now)>=0);if(v<0){rotaryModel.message("NO FRESH COMPARISON",now);sonicEvent(Sonic::Cue::Warning);}else rotaryModel.message(action==15?"CAPSULE 1 ECHO":"CAPSULE 2 ECHO",now);return;}
#if DIAL_HANDOVER_UX
 case 18:rotaryModel.message(receiverOutputs.matrixStatus(simulated),now);return;
 case 19:rotaryModel.message(receiverOutputs.audioStatus(simulated,studioAudio),now);return;
#endif
 default:return;
 }
 sonicEvent(Sonic::Cue::Applied);
}
#endif
void applyRotary(RotaryUI::Result result){
 using I=RotaryUI::Intent;
 if(result.kind==I::None)return;
 if(result.kind==I::Sync){if(!simulated)invalidate("DIAL_SYNC");return;}
 if(!ready()||!displayQueue||sensorHealth!=ReportHardware::SensorHealth::Healthy)return;
 const bool confirmed=!pending&&!queryPending&&dial.value==actual&&(actualKnown||simulated);
#if DIAL_STUDIO_UX
 if(studioJournal.active)return;
#if DIAL_BLOCKS_GAME
 if(result.kind==I::GameStart){
  if(!confirmed||timeSession.locked()||focus.running||studioPause.paused()||stopwatch.running){rotaryModel.message("NO ACTION / WAIT",millis());return;}
  studioArt.stop();rotary.cancel();rotaryModel.page=WhiteUI::Page::BlocksGame;rotaryModel.game.start(millis());rotaryModel.lastInput=millis();rotaryModel.notice="";return;
 }
#endif
 if(result.kind==I::StudioAction){if(confirmed&&(rotaryModel.confirmed()||simulated))studioAction(result.value,millis());return;}
 if(result.kind==I::Brightness){result.value=studioDNA.transform(result.value,dial.step,millis());}
#endif
 #if DIAL_SONIC_UX
 if(confirmed&&result.kind==I::Trout){
#if DIAL_HANDOVER_UX
 if(simulated||!receiverOutputs.known||!receiverOutputs.audio||!studioAudio){rotaryModel.message(receiverOutputs.audioStatus(simulated,studioAudio),millis());return;}
#endif
#if DIAL_ADAPTIVE_UX
  sonicEvent(Sonic::Cue::Secret);
#else
  sonicEvent(Sonic::Cue::Trout);
#endif
  rotaryModel.message("MELODY REQUEST",millis());return;}
#if DIAL_ADAPTIVE_UX
 if(confirmed){uint32_t now=millis();
#if DIAL_CONTEXT_UX
  if(result.kind==I::StopwatchToggle){
#if DIAL_TIME_PAGES
 if(focus.running||studioPause.paused()){rotaryModel.message("TIMER ACTIVE",now);return;}
#endif
 stopwatch.toggle(now);rotaryModel.message(stopwatch.running?"STOPWATCH STARTED":"STOPWATCH STOPPED",now);sonicEvent(Sonic::Cue::Applied);return;}
  if(result.kind==I::StopwatchStatus){rotaryModel.message(ContextServices::elapsedText(stopwatch.minutes(now)),now);return;}
  const int band=contextBand(now);
  if(result.kind==I::Teach){if(contextPrefs.teach(band,actual)){rotaryModel.message("PREFERENCE TAUGHT",now);sonicEvent(Sonic::Cue::Applied);}else{rotaryModel.message("WAIT FOR SENSOR",now);sonicEvent(Sonic::Cue::Warning);}return;}
  if(result.kind==I::Preview){int v=contextPrefs.preview(band,now);rotaryModel.message(ContextServices::previewText(v),now);if(v<0)sonicEvent(Sonic::Cue::Warning);
#if DIAL_HANDOVER_UX
 else Handover::resumePreview(rotary,rotaryModel,now);
#endif
 return;}
  if(result.kind==I::ClearContext){contextPrefs.clear();rotaryModel.message("PREFERENCES CLEARED",now);sonicEvent(Sonic::Cue::Applied);return;}
  if(result.kind==I::Scene||result.kind==I::ApplyContext){
   int v=result.kind==I::Scene?ContextServices::scene(result.value):contextPrefs.apply(band,now);
   if(!WhiteUI::percentOK(v)){rotaryModel.message("PREVIEW REQUIRED",now);sonicEvent(Sonic::Cue::Warning);return;}
   contextPrefs.clearPreview();endpointQueued=-1;
   if(v==actual){rotaryModel.message("ALREADY APPLIED",now);sonicEvent(Sonic::Cue::Applied);return;}
   dial.sync(v);rotaryModel.message("BRIGHTNESS REQUEST",now);return;
  }
#endif
  if(result.kind==I::FocusStart){
#if DIAL_TIME_PAGES
 if(focus.running||studioPause.paused()||stopwatch.running){rotaryModel.message("TIME TOOL ALREADY ACTIVE",now);return;}
#endif
 if(focus.start(result.value,now)){
#if DIAL_TIME_PAGES
 timeSession.resetTimer();
#endif
#if DIAL_STUDIO_UX
 studioPause.clear();
#endif
alerts.clear(Adaptive::Alerts::FocusDone);rotaryModel.message(Adaptive::focusText(focus,now),now);sonicEvent(Sonic::Cue::Applied);}return;}
  if(result.kind==I::FocusCancel){focus.cancel();
#if DIAL_TIME_PAGES
 timeSession.resetTimer();
#endif
#if DIAL_STUDIO_UX
 studioPause.clear();
#endif
alerts.clear(Adaptive::Alerts::FocusDone);rotaryModel.message("FOCUS TIMER OFF",now);sonicEvent(Sonic::Cue::Cancel);return;}
  if(result.kind==I::FocusStatus){
#if DIAL_STUDIO_UX
 if(studioPause.paused()){rotaryModel.message("FOCUS PAUSED",now);return;}
#endif
 rotaryModel.message(Adaptive::focusText(focus,now),now);return;}
  if(result.kind==I::WatchToggle){
#if DIAL_HANDOVER_UX
 if(!watch.enabled&&(simulated||!receiverOutputs.known||!receiverOutputs.ambient||!AMBIENT_RECOMMENDATION_ENABLED)){rotaryModel.message("AMBIENT UNAVAILABLE",now);return;}
#endif
 watch.set(!watch.enabled);alerts.clear(Adaptive::Alerts::AmbientChanged);rotaryModel.message(watch.enabled?"AMBIENT ALERT ON":"AMBIENT ALERT OFF",now);sonicEvent(Sonic::Cue::Applied);return;}
  if(result.kind==I::WatchStatus){rotaryModel.message(!watch.enabled?"AMBIENT ALERT OFF":!rotaryModel.current.ambientValid||!rotaryModel.current.classified?"WAIT FOR SENSOR":!watch.baseline?"LEARNING BASELINE":"AMBIENT ALERT ON",now);return;}
 }
#endif
#endif
 if(result.kind==I::Brightness){rotateBrightness(result.value);}
 else if(confirmed&&result.kind==I::Preset&&WhiteUI::percentOK(result.value)){endpointQueued=-1;
#if DIAL_HANDOVER_UX
 if(result.value==actual){rotaryModel.message("ALREADY APPLIED",millis());sonicEvent(Sonic::Cue::Applied);return;}
#endif
 dial.sync(result.value);rotaryModel.message("PRESET REQUEST",millis());}
 else if(confirmed&&(result.kind==I::Step||result.kind==I::SuggestedStep)){
  if(result.kind==I::SuggestedStep&&ambient.suggested(millis(),AMBIENT_RECOMMENDATION_ENABLED,AMBIENT_DARK_THRESHOLD,AMBIENT_LOW_IS_DARK)!=result.value){rotaryModel.message("NO FRESH SUGGESTION",millis());return;}
  endpointQueued=-1;dial.profile(result.value);rotaryModel.message("STEP APPLIED",millis());
#if DIAL_SONIC_UX
  sonicEvent(Sonic::Cue::Applied);
#endif
 }
 else if(confirmed&&result.kind==I::Readback){
#if DIAL_HANDOVER_UX
 if(simulated||!receiverOutputs.known||!receiverOutputs.audio||!studioAudio){rotaryModel.message(receiverOutputs.audioStatus(simulated,studioAudio),millis());return;}
#endif
 if(simulated)feedback("SIM_READBACK");else if(!sendRequest(FEEDBACK_TOPIC,++seq,actual,"confirm"))invalidate("READBACK_FAILED");else rotaryModel.message("READBACK REQUEST",millis());}
}
void serviceRotary(){
 uint32_t now=millis();bool healthy=sensorHealth==ReportHardware::SensorHealth::Healthy;
 rotaryModel.tick(now);
#if DIAL_BLOCKS_GAME
 rotaryModel.game.tick(now,healthy);
 if(rotaryModel.game.locked()){rotaryModel.page=WhiteUI::Page::BlocksGame;rotary.cancel();}
#endif
 bool allowed=displayQueue&&ready()&&healthy;
 bool confirmed=allowed&&!pending&&!queryPending&&dial.value==actual&&(actualKnown||simulated);
#if DIAL_HANDOVER_UX
 if(!confirmed&&!rotary.brightnessMode())rotary.cancel();
 if(confirmed)Handover::keepMenu(rotaryModel,rotary,now);
#endif
#if DIAL_SONIC_UX
 bool wasEditing=rotary.editing;uint32_t noticeAt=rotaryModel.noticeAt;const char* notice=rotaryModel.notice;
#endif
#if DIAL_STUDIO_UX
 if(studioJournal.expired(now)){invalidate("RESTORE_TIMEOUT");allowed=false;confirmed=false;rotaryModel.message("RESTORE UNCERTAIN",now);}
 if(studioJournal.active){rotary.cancel();}else{
  if(studioArt.tick(now,confirmed&&rotaryModel.visiblePage()==WhiteUI::Page::Guide)){rotaryModel.message("ROTATE TO BROWSE",now);}
  if(!studioArt.active)applyRotary(rotary.tick(rotaryModel,now,allowed,confirmed));
 }
 confirmed=allowed&&!pending&&!queryPending&&dial.value==actual&&(actualKnown||simulated);
 if(confirmed&&!studioJournal.active)studioJournal.observe(studioProfile());
 if(studioRestoreCue){studioRestoreCue=false;if(confirmed)sonicEvent(Sonic::Cue::Applied);}
#else
 applyRotary(rotary.tick(rotaryModel,now,allowed,confirmed));
#endif
 rotarySave(now);
#if DIAL_ADAPTIVE_UX
 if(focus.tick(now))alerts.add(Adaptive::Alerts::FocusDone,now);
#if !DIAL_HANDOVER_UX
 const auto& s=rotaryModel.current;
#endif
 // Reject stale, unclassified and simulated samples. No autonomous actuator changes.
#if DIAL_HANDOVER_UX
 const bool ambientFresh=contextFresh(now);
#else
 const bool ambientFresh=!simulated&&s.ambientValid&&s.classified;
#endif
#if DIAL_CONTEXT_UX
 stopwatch.tick(now);
#if DIAL_TIME_PAGES
 timeSession.update(rotaryModel,rotary,focus,studioPause,stopwatch,now);
#endif

 contextPrefs.validate(contextBand(now),now);
#if DIAL_HANDOVER_UX
 if(!ready()||!healthy||pending||dial.value!=actual||rotaryModel.page!=WhiteUI::Page::Suggestion)contextPrefs.clearPreview();
#else
 if(!confirmed||rotaryModel.visiblePage()!=WhiteUI::Page::Suggestion)contextPrefs.clearPreview();
#endif
#endif
 if(!ambientFresh)alerts.clear(Adaptive::Alerts::AmbientChanged);
#if DIAL_HANDOVER_UX
 if(watch.observe(ambientFresh,ambient.raw,ambient.sampled,now,AMBIENT_DARK_THRESHOLD,AMBIENT_LOW_IS_DARK))alerts.add(Adaptive::Alerts::AmbientChanged,now);
#else
 if(watch.observe(ambientFresh,s.raw,s.sampleId,now,AMBIENT_DARK_THRESHOLD,AMBIENT_LOW_IS_DARK))alerts.add(Adaptive::Alerts::AmbientChanged,now);
#endif
 // Defer non-critical alerts during menu selection or active rotation; expire after 60 s.
 int event=alerts.take(now,confirmed&&!rotary.editing&&!rotary.armed&&strcmp(rotaryModel.notice,"SAVE FAILED")&&uint32_t(now-rotaryModel.lastInput)>=1500u);
 if(event>=0){
#if DIAL_STUDIO_UX
 studioArt.stop();
#endif
 rotaryModel.message(event==Adaptive::Alerts::FocusDone?"FOCUS COMPLETE":"AMBIENT CHANGED",now);sonicEvent(Sonic::Cue::Trout);}
 if(!rotary.editing&&!rotary.armed&&rotaryModel.visiblePage()==WhiteUI::Page::Activity&&!rotaryModel.notice[0]&&(focus.running||focus.finished))rotaryModel.message(Adaptive::focusText(focus,now),now);
#if DIAL_CONTEXT_UX
 // Both display and matrix consume the same semantic projection; no renderer changes.
 rotaryModel.contextKind=0;rotaryModel.contextValue=-1;
 if(confirmed&&!pending&&!queryPending&&dial.value==actual&&strcmp(rotaryModel.notice,"SAVE FAILED")&&strcmp(rotaryModel.notice,"AMBIENT CHANGED")){
  auto p=rotaryModel.visiblePage();
  if((p==WhiteUI::Page::Favorites||p==WhiteUI::Page::Suggestion)&&(!strcmp(rotaryModel.notice,"BRIGHTNESS APPLIED")||!strcmp(rotaryModel.notice,"ALREADY APPLIED")||!strcmp(rotaryModel.notice,"SIMULATED APPLIED")
#if DIAL_HANDOVER_UX
 ||!strcmp(rotaryModel.notice,"PROFILE RESTORED")||!strcmp(rotaryModel.notice,"SIMULATED RESTORE")
#endif
 )){rotaryModel.contextKind=5;rotaryModel.contextValue=actual;}
  else if(p==WhiteUI::Page::Favorites&&rotary.editing&&rotary.option>=6&&rotary.option<=8){rotaryModel.contextKind=1;rotaryModel.contextValue=ContextServices::scene(rotary.option-6);}
  else if(p==WhiteUI::Page::Suggestion&&contextPrefs.previewed&&
#if DIAL_HANDOVER_UX
 (!rotary.editing||rotary.option==3||rotary.option==4)
#else
 !rotary.editing&&!rotary.armed&&rotaryModel.notice==ContextServices::previewText(contextPrefs.previewValue)
#endif
 ){rotaryModel.contextKind=2;rotaryModel.contextValue=contextPrefs.previewValue;}
  else if(p==WhiteUI::Page::Activity&&!rotary.editing&&!rotary.armed){
   if(
#if DIAL_HANDOVER_UX
 !strncmp(rotaryModel.notice,"ELAPSED ",8)
#else
 rotaryModel.notice==ContextServices::elapsedText(stopwatch.minutes(now))
#endif
 ){rotaryModel.contextKind=4;rotaryModel.contextValue=stopwatch.minutes(now);}
   else if(focus.running||focus.finished){rotaryModel.contextKind=3;rotaryModel.contextValue=focus.minutes(now);}
  }
 }
#if DIAL_STUDIO_UX
 if(confirmed&&!studioJournal.active&&!rotaryModel.blank(now)&&strcmp(rotaryModel.notice,"SAVE FAILED")&&strcmp(rotaryModel.notice,"AMBIENT CHANGED")&&strcmp(rotaryModel.notice,"FOCUS COMPLETE")){
  auto p=rotaryModel.visiblePage();
  if(p==WhiteUI::Page::Favorites&&rotary.editing&&(rotary.option==10||rotary.option==12||rotary.option==13)){
   auto c=studioJournal.candidate(rotary.option==10?0:rotary.option==12?1:2);
   if(c.valid()){rotaryModel.contextKind=6;rotaryModel.contextValue=c.brightness;}
  }else if(p==WhiteUI::Page::Trend&&!strcmp(rotaryModel.notice,"AMBIENT RHYTHM")){
   int v=Studio::rhythm(rotaryModel.history,contextBand(now)>=0);if(v>=0){rotaryModel.contextKind=7;rotaryModel.contextValue=v;}
  }else if(p==WhiteUI::Page::Trend&&(!strcmp(rotaryModel.notice,"CAPSULE 1 ECHO")||!strcmp(rotaryModel.notice,"CAPSULE 2 ECHO"))){
   int v=Studio::echo(studioJournal.candidate(!strcmp(rotaryModel.notice,"CAPSULE 1 ECHO")?0:1),ambient.raw,contextBand(now)>=0);if(v>=0){rotaryModel.contextKind=11;rotaryModel.contextValue=v;}
  }else if(p==WhiteUI::Page::Activity&&studioPause.paused()&&!rotary.editing&&!rotary.armed&&strcmp(rotaryModel.notice,"STOPWATCH RESET")&&strcmp(rotaryModel.notice,"FOCUS COMPLETE")&&rotaryModel.contextKind!=4){rotaryModel.contextKind=10;rotaryModel.contextValue=studioPause.minutes();}
  else if(p==WhiteUI::Page::Guide&&studioArt.active){rotaryModel.contextKind=8;rotaryModel.contextValue=studioArt.note+1;}
  else if(p==WhiteUI::Page::Performance&&!strcmp(rotaryModel.notice,"INTERACTION RHYTHM")){rotaryModel.contextKind=9;rotaryModel.contextValue=studioDNA.pace();}
  else if(p==WhiteUI::Page::Control&&!strcmp(rotaryModel.notice,"DIAL DNA ON")){rotaryModel.contextKind=9;rotaryModel.contextValue=studioDNA.pace();}
 }
#endif
#endif
#endif
#if DIAL_SONIC_UX
 if(!allowed){stopDecorative();}

 else if(!wasEditing&&rotary.editing)sonicEvent(Sonic::Cue::Enter);
 else if(noticeAt!=rotaryModel.noticeAt||strcmp(notice,rotaryModel.notice)){
  const char* n=rotaryModel.notice;
  if(!strcmp(n,"SETTING UPDATED")||!strcmp(n,"SETTINGS SAVED")||!strcmp(n,"ALREADY SAVED")||!strcmp(n,"DEFAULTS LOADED")||!strcmp(n,"PRESET STORED")||!strcmp(n,"SESSION RESET"))sonicEvent(Sonic::Cue::Applied);
  else if(!strcmp(n,"CANCELLED"))sonicEvent(Sonic::Cue::Cancel);
  else if(!strcmp(n,"SAVE FAILED")||!strcmp(n,"NO ACTION / WAIT")||!strcmp(n,"EMPTY PRESET")||!strcmp(n,"NO FRESH SUGGESTION")||!strcmp(n,"SAVE LATER"))sonicEvent(Sonic::Cue::Warning);
 }
#endif
}
void serviceRotaryMatrix(){
 uint32_t now=millis();bool healthy=sensorHealth==ReportHardware::SensorHealth::Healthy;
 // Context is best-effort, expires at receiver; never mutates brightness.
 static uint32_t last=0;static int previous=0;
 auto mx=rotary.matrix(rotaryModel,now,healthy);
#if DIAL_HANDOVER_UX
 if(healthy&&rotaryModel.confirmed()&&!rotaryModel.blank(now)&&!rotaryModel.current.ambientValid&&(rotaryModel.visiblePage()==WhiteUI::Page::Environment||rotaryModel.visiblePage()==WhiteUI::Page::Trend)&&(!rotary.dir||uint32_t(now-rotary.arrowAt)>=350u))mx={11,100};
#endif
 #if DIAL_ADAPTIVE_UX
 if(healthy&&rotaryModel.confirmed()&&!rotaryModel.blank(now)&&!rotary.editing&&!rotary.armed&&(!rotary.dir||uint32_t(now-rotary.arrowAt)>=350u)&&strcmp(rotaryModel.notice,"SAVE FAILED")){
  // Keep the original matrix patterns; the context chooses their meaning.
  if(!strcmp(rotaryModel.notice,"AMBIENT CHANGED")&&rotaryModel.current.ambientValid)mx={3,100};
  else if(!strcmp(rotaryModel.notice,"FOCUS COMPLETE"))mx={2,0};
#if !DIAL_CONTEXT_UX
  else if(rotaryModel.visiblePage()==WhiteUI::Page::Activity&&(focus.running||focus.finished))mx={2,focus.minutes(now)};
#endif
 }
#endif
#if DIAL_CONTEXT_UX
 if(healthy&&rotaryModel.confirmed()&&!rotaryModel.blank(now)&&rotaryModel.contextKind&&WhiteUI::percentOK(rotaryModel.contextValue)&&(!rotary.dir||uint32_t(now-rotary.arrowAt)>=350u)&&strcmp(rotaryModel.notice,"SAVE FAILED")&&strcmp(rotaryModel.notice,"AMBIENT CHANGED")&&strcmp(rotaryModel.notice,"FOCUS COMPLETE"))mx={2,rotaryModel.contextValue};
#endif
#if DIAL_STUDIO_UX
 if(healthy&&rotaryModel.confirmed()&&!rotaryModel.blank(now)&&rotaryModel.contextKind==8&&rotaryModel.contextValue>=1&&rotaryModel.contextValue<=8)mx={2,rotaryModel.contextValue};
#endif
#if DIAL_BLOCKS_GAME
 if(rotaryModel.game.locked())mx=rotary.matrix(rotaryModel,now,healthy);
#endif
 if(pending||queryPending||dial.value!=actual)mx={11,100};
 int code=RotaryWire::encode(mx.mode,mx.value);
 if(!simulated&&ready()&&!queryPending&&uint32_t(now-last)>=150u&&(code!=previous||uint32_t(now-last)>=500u)){
  StaticJsonDocument<256> d;d["seq"]=++seq;d["source"]=source;d["boot"]=receiverBoot;d["value"]=mx.mode*101+mx.value;d["event"]="matrix";
  char out[256];size_t n=serializeJson(d,out,sizeof(out));last=now;
  if(!d.overflowed()&&n<sizeof(out)&&mqtt.publish(FEEDBACK_TOPIC,reinterpret_cast<const uint8_t*>(out),n,false))previous=code;
 }
}
#endif
void rotate(int clicks){
#if DIAL_ROTARY_ONLY
#if DIAL_BLOCKS_GAME
 if(clicks&&rotaryModel.game.locked()){
  uint32_t t=millis();bool healthy=sensorHealth==ReportHardware::SensorHealth::Healthy;
  rotaryModel.game.tick(t,healthy);
  if(!healthy||rotaryModel.game.turn(clicks,t,displayQueue&&ready()&&!pending&&!queryPending&&dial.value==actual))return;
  rotary.cancel();rotaryModel.lastInput=t;rotaryModel.notice="";
 }
#endif
#if DIAL_TIME_PAGES
 if(clicks&&sensorHealth==ReportHardware::SensorHealth::Healthy&&displayQueue&&timeSession.locked()){
  uint32_t t=millis();if(focus.tick(t))alerts.add(Adaptive::Alerts::FocusDone,t);stopwatch.tick(t);
  timeSession.update(rotaryModel,rotary,focus,studioPause,stopwatch,t);
  bool stopped=false;bool consumed=timeSession.turn(rotaryModel,rotary,focus,studioPause,stopwatch,alerts,t,ready()&&!pending&&!queryPending&&dial.value==actual,stopped);
  if(stopped){sonicEvent(Sonic::Cue::Cancel);rotaryModel.message("TIME STOPPED",t);}
  if(consumed)return;
 }
#endif
#if DIAL_STUDIO_UX
 if(studioJournal.active)return;
 if(studioArt.active&&uint32_t(millis()-studioArt.at)>=5000u)studioArt.stop();
 if(studioArt.active){
  if(!ready()||pending||queryPending||dial.value!=actual||sensorHealth!=ReportHardware::SensorHealth::Healthy){studioArt.stop();return;}
  int note=studioArt.turn(clicks,millis());if(note>=0){rotaryModel.lastInput=millis();rotaryModel.message("ROTATE TO PLAY",millis());sonicEvent(Sonic::Cue(int(Sonic::Cue::Note0)+note));}return;
 }
 if(!rotary.brightnessMode())studioDNA.reset();
#endif
#if DIAL_CALM_UX
 if(!ready()||!displayQueue||sensorHealth!=ReportHardware::SensorHealth::Healthy){rotary.cancel();return;}
#if DIAL_HANDOVER_UX
 if((pending||queryPending||dial.value!=actual)&&!rotary.brightnessMode()){rotary.cancel();return;}
#endif
 clicks=rotary.filterClicks(rotaryModel,clicks,millis());if(!clicks)return;
#endif
#if DIAL_SONIC_UX
 if(clicks){stopDecorative();if(!rotary.brightnessMode()&&displayQueue&&ready()&&sensorHealth==ReportHardware::SensorHealth::Healthy)sonicEvent(rotary.editing?Sonic::Cue::Option:clicks>0?Sonic::Cue::Up:Sonic::Cue::Down);}
#endif
 applyRotary(rotary.turn(rotaryModel,clicks,millis(),displayQueue&&ready()&&sensorHealth==ReportHardware::SensorHealth::Healthy));
#else
 rotateBrightness(clicks);
#endif
}
#if DIAL_AS5600
// Read-only register access: no sensor configuration/OTP writes, no motor pins.
AngleInput angleInput;
#if DIAL_ROTARY_ONLY
DialLogic rotaryAngle; RotaryUI::MotionGuard rotaryMotion; bool previousBrightness=false;
#endif
bool sensorHealthy=false;
uint32_t lastDiagnostic=0;
struct Sample {uint16_t raw;uint8_t status;bool ok;uint32_t at,number;ReportHardware::SensorHealth health;};
QueueHandle_t samples=nullptr;
SampleGuard sampleGuard;
uint16_t latestRaw=0; uint8_t latestStatus=0;
constexpr uint8_t AS5600_ADDR=ReportHardware::ANGLE_ADDRESS;
bool readRegister(uint8_t reg,uint8_t *out,size_t count){
 Wire.beginTransmission(AS5600_ADDR);
 if(Wire.write(reg)!=1){Wire.endTransmission(true);return false;}
 if(Wire.endTransmission(false)!=0)return false;
 if(Wire.requestFrom(AS5600_ADDR,count,true)!=count){while(Wire.available())Wire.read();return false;}
 for(size_t i=0;i<count;++i){int b=Wire.read();if(b<0)return false;out[i]=(uint8_t)b;}
 return true;
}
// I2C is owned exclusively by this task. A bounded mailbox prevents old samples
// from being replayed after a blocking MQTT connection attempt.
void sensorTask(void*){
 bool wireReady=false;uint32_t lastTry=millis()-1000u,number=0;
 for(;;){
  uint32_t now=millis();
  if(!wireReady && uint32_t(now-lastTry)>=1000u){
   lastTry=now;wireReady=Wire.begin(ANGLE_SDA,ANGLE_SCL,100000u);
   if(wireReady)Wire.setTimeOut(20);
  }
  Sample sample={0,0,false,now,++number,ReportHardware::SensorHealth::ReadFailed};uint8_t bytes[2]={};
  if(wireReady&&readRegister(ReportHardware::STATUS_REGISTER,&sample.status,1)){
   sample.health=ReportHardware::magnetHealth(sample.status);
   if(sample.health==ReportHardware::SensorHealth::Healthy){
    sample.ok=readRegister(ReportHardware::RAW_REGISTER,bytes,2)&&decodeAngle(sample.status,bytes[0],bytes[1],sample.raw);
    if(!sample.ok)sample.health=ReportHardware::SensorHealth::ReadFailed;
   }
  }
  sample.at=millis();xQueueOverwrite(samples,&sample);
  vTaskDelay(pdMS_TO_TICKS(ANGLE_INTERVAL_MS));
 }
}
void discardMotion(){angleInput.reset(dial);dial.value=pending?inFlight:actual;endpointQueued=-1;
#if DIAL_ROTARY_ONLY
 rotary.cancel();angleInput.reset(rotaryAngle);rotaryMotion.clear();
#if DIAL_STUDIO_UX
 studioDNA.reset();studioArt.stop();
 if(studioJournal.active){studioJournal.abort();rotaryModel.message("RESTORE UNCERTAIN",millis());}
#endif
#endif
}
void serviceSensor(){
 if(!samples)return;
 Sample sample;
 uint32_t now=millis();
 if(xQueueReceive(samples,&sample,0)!=pdTRUE){
  if(sensorHealthy&&sampleGuard.expired(now)){sensorHealthy=false;sensorHealth=ReportHardware::SensorHealth::Stale;discardMotion();feedback("SENSOR_SAMPLE_TIMEOUT");}
  return;
 }
 now=millis();latestStatus=sample.status;
 sensorHealth=uint32_t(now-sample.at)>100u?ReportHardware::SensorHealth::Stale:sample.health;
 if(!sampleGuard.observe(sample.number,sample.at,now)){discardMotion();feedback("SAMPLE_GAP_REBASE");}
 if(!sample.ok || uint32_t(now-sample.at)>100u){
  if(sensorHealthy)feedback("SENSOR_LOST");sensorHealthy=false;discardMotion();
 }else{
  latestRaw=sample.raw;
  if(!sensorHealthy){feedback("SENSOR_READY");angleInput.reset(dial);}
  sensorHealthy=true;
  int clicks=0;
#if DIAL_ROTARY_ONLY
  bool bright=rotary.brightnessMode();
  if(bright!=previousBrightness){angleInput.reset(rotaryAngle);previousBrightness=bright;
#if DIAL_STUDIO_UX
   studioDNA.reset();
#endif
  }
  rotaryAngle.value=50;rotaryAngle.step=bright?dial.step:10;
  if(!angleInput.update(rotaryAngle,sample.raw,sample.at,(ready()
#if DIAL_TIME_PAGES
 ||timeSession.locked()
#endif
#if DIAL_BLOCKS_GAME
 ||rotaryModel.game.locked()
#endif
 )&&displayQueue,ANGLE_REVERSED,clicks)){rotary.cancel();rotaryMotion.clear();}
  else {
   if(rotaryMotion.moved(sample.raw)){
#if DIAL_SONIC_UX
    stopDecorative();
#endif
#if DIAL_BLOCKS_GAME
    if(rotaryModel.game.running())rotaryModel.game.motion(now);
#endif
    rotary.motion(rotaryModel,now);
   }
   if(clicks)rotate(clicks);
  }
#else
  if(angleInput.update(dial,sample.raw,sample.at,ready(),ANGLE_REVERSED,clicks)&&clicks)rotate(clicks);
#endif
 }
 if(uint32_t(now-lastDiagnostic)>=1000u){
  lastDiagnostic=now;
  Serial.printf("AS5600 ok=%d status=0x%02X raw=%u angle=%.2f actual=%d desired=%d\n",sensorHealthy,(unsigned)latestStatus,(unsigned)latestRaw,latestRaw*360.0/ReportHardware::ANGLE_COUNTS,actual,dial.value);
  Serial.printf("SENSOR_HEALTH %s\n",ReportHardware::healthName(sensorHealth));
 }
}
#endif
void command(const char* s){
#if DIAL_ROTARY_ONLY
 if(strcmp(s,"?")!=0){feedback("ROTARY_ONLY");return;}
#endif
#if DIAL_LCD
 if(whiteUiCommand(s))return;
#endif

 if(!strcmp(s,"+")){rotate(1);return;}if(!strcmp(s,"-")){rotate(-1);return;}
 if(!strcmp(s,"continuous")||!strcmp(s,"profile10")||!strcmp(s,"profile25")){
  if(!ready()||pending||queryPending||dial.value!=actual){feedback("WAIT_ACK");return;}
  endpointQueued=-1;dial.profile(!strcmp(s,"continuous")?1:!strcmp(s,"profile10")?10:25);Serial.printf("PROFILE step=%d\n",dial.step);return;
 }
 if(!strcmp(s,"recommend")){previewAt=millis();previewRecommendation=ambient.suggested(previewAt,AMBIENT_RECOMMENDATION_ENABLED,AMBIENT_DARK_THRESHOLD,AMBIENT_LOW_IS_DARK);printInterface();return;}
 if(!strcmp(s,"accept")){
  int proposed=ambient.suggested(millis(),AMBIENT_RECOMMENDATION_ENABLED,AMBIENT_DARK_THRESHOLD,AMBIENT_LOW_IS_DARK);
  if(!ready()||pending||queryPending||dial.value!=actual){feedback("WAIT_FOR_CONFIRMED_STATE");return;}
  if(!proposed||proposed!=previewRecommendation||uint32_t(millis()-previewAt)>3000u){previewRecommendation=0;feedback("NO_FRESH_RECOMMENDATION");return;}
  previewRecommendation=0;
  endpointQueued=-1;dial.profile(proposed);feedback("PROFILE_ACCEPTED");printInterface();return;
 }
 if(!strcmp(s,"?")){printInterface();
#if DIAL_HANDOVER_UX
 const auto& o=lastObservation;
 Serial.printf("UX_OBS page=%u mode=%u option=%d count=%d desired=%d applied=%d step=%d live=%d sensor=%d pending=%d simulation=%d fresh=%d\n",unsigned(o.page),unsigned(o.mode),o.option,o.options,o.desired,o.applied,o.step,o.live,o.sensorHealthy,o.pending,o.simulation,Handover::current(o,millis()));
 Serial.printf("OUTPUTS known=%d matrix_bus=%d audio_init=%d ambient_enabled=%d\n",receiverOutputs.known,receiverOutputs.matrix,receiverOutputs.audio,receiverOutputs.ambient);
#endif
 Serial.printf("mode=%s ready=%d actual=%d desired=%d pending=%d step=%d source=%s\n",simulated?"SIM":"MQTT",ready(),actual,dial.value,pending,dial.step,source);return;}
 if(!strcmp(s,"confirm")){
  if(!ready()||pending||queryPending||dial.value!=actual){feedback("WAIT_FOR_CONFIRMED_STATE");return;}
  if(simulated){Serial.printf("SIM_CONFIRM value=%d (no remote audio)\n",actual);return;}
  if(sendRequest(FEEDBACK_TOPIC,++seq,actual,"confirm"))Serial.println("CONFIRM_REQUEST_SENT (audio delivery unverified)");
  else invalidate("PUBLISH_FAILED");
  return;
 }
 if(!strcmp(s,"sync")){if(!simulated)invalidate("MANUAL_SYNC");return;}
 if(!strncmp(s,"angle ",6)){
#if DIAL_AS5600
  feedback("SERIAL_ANGLE_DISABLED_IN_SENSOR_MODE");return;
#endif
  if(!ready()){feedback("NOT_READY");return;}
  char* end=nullptr;double a=strtod(s+6,&end);int clicks=0;
  if(end==s+6||*end||!dial.angle(a,clicks)){dial.initialized=false;dial.residual=0;dial.endpointResidual=0;feedback("INVALID_ANGLE");return;}
  rotate(clicks);return;
 }
 char* end=nullptr;errno=0;long v=strtol(s,&end,10);
 if(end!=s&&!*end&&!errno&&v>=0&&v<=100){
  if(!ready()){feedback("NOT_READY");return;}
  endpointQueued=-1;dial.sync((int)v);if(pending)feedback("QUEUED_LATEST");return;
 }
 feedback("INVALID_COMMAND");
}
void serialInput(){
 for(unsigned i=0;i<128&&Serial.available();++i){
  auto result=serialFrame.feed((char)Serial.read());
  if(result==SerialFrame<80>::Rejected)feedback("LINE_TOO_LONG_OR_INVALID");
  else if(result==SerialFrame<80>::Complete)command(serialFrame.line);
 }
}
void setup(){
 Serial.begin(115200);
 snprintf(source,sizeof(source),"dial_%08lx",(unsigned long)esp_random());
 snprintf(clientId,sizeof(clientId),"%s",source);seq=esp_random();
 Serial.printf("Motor-free sender %s\n",simulated?"USB simulation":"MQTT");
 if(!simulated){
  WiFi.mode(WIFI_STA);WiFi.begin(WIFI_SSID,WIFI_PASSWORD);
  mqtt.setServer(MQTT_HOST,MQTT_PORT);mqtt.setCallback(onMessage);mqtt.setSocketTimeout(2);mqtt.setKeepAlive(15);usable=mqtt.setBufferSize(768);
  if(!usable)feedback("MQTT_BUFFER_FAILED");
 }
#if DIAL_AS5600
 Serial.println("AS5600 sensor-only mode; motor output is NOT implemented");
 samples=xQueueCreate(1,sizeof(Sample));
 if(!samples||xTaskCreate(sensorTask,"angle",4096,nullptr,2,nullptr)!=pdPASS){if(samples)vQueueDelete(samples);samples=nullptr;feedback("SENSOR_TASK_FAILED");}
#endif
 #if DIAL_LCD
#if DIAL_ROTARY_ONLY
 rotaryStorage=rotaryPrefs.begin("ad-white",false);
 if(rotaryStorage&&rotaryPrefs.getBytesLength("settings")==sizeof(rotaryPersisted)&&rotaryPrefs.getBytes("settings",rotaryPersisted,sizeof(rotaryPersisted))==sizeof(rotaryPersisted))rotarySaved=rotaryModel.settings.decode(rotaryPersisted,sizeof(rotaryPersisted));
#if DIAL_BLOCKS_GAME
 rotaryModel.settings.applyBootTheme();
#endif
 rotaryModel.lastInput=millis();
 displayQueue=xQueueCreate(1,sizeof(WhiteUI::Model));
 if(!displayQueue||xTaskCreate(rotaryDisplayTask,"display",6144,nullptr,1,nullptr)!=pdPASS){if(displayQueue)vQueueDelete(displayQueue);displayQueue=nullptr;feedback("DISPLAY_TASK_FAILED");}
#else
 displayQueue=xQueueCreate(1,sizeof(DisplaySnapshot));
 uiQueue=xQueueCreate(8,sizeof(WhiteUI::Request));
 if(!displayQueue || !uiQueue ||
   xTaskCreate(displayTask,"display",6144,nullptr,1,nullptr)
   !=pdPASS) {

    if(displayQueue)vQueueDelete(displayQueue);
    if(uiQueue)vQueueDelete(uiQueue);

    displayQueue=nullptr;
    uiQueue=nullptr;

    feedback("DISPLAY_TASK_FAILED");
}
#endif
#endif
#if DIAL_HANDOVER_UX
 Serial.println("ROTARY ONLY / ? read-only status / motor output not implemented");
#else
 Serial.println("Commands: + - continuous angle 0..359.99 0..100 ? confirm sync profile10 profile25 recommend accept");
#endif
}
void loop(){
 network();serialInput();
#if DIAL_AS5600
 serviceSensor();
#endif
#if DIAL_ROTARY_ONLY
 serviceDisplay();
 serviceRotary();
#if DIAL_HANDOVER_UX
 dispatch();
 if(displayQueue){
  const auto expected=interfaceState(simulated,ready(),pending,queryPending,dial.value,actual);
  const auto expectedView=expected==InterfaceState::Simulation?WhiteUI::State::Simulation:expected==InterfaceState::Confirmed?WhiteUI::State::Confirmed:expected==InterfaceState::Pending?WhiteUI::State::Pending:WhiteUI::State::Unavailable;
  const bool changed=rotaryModel.current.desired!=dial.value||rotaryModel.current.actual!=((actualKnown||simulated)?actual:-1)||rotaryModel.current.step!=dial.step||rotaryModel.current.state!=expectedView||strcmp(rotaryModel.current.sensor,ReportHardware::healthName(sensorHealth));
  if(changed)serviceDisplay(true);
  if(pending||queryPending||dial.value!=actual||!ready()||sensorHealth!=ReportHardware::SensorHealth::Healthy){rotaryModel.contextKind=0;rotaryModel.contextValue=-1;}
  xQueueOverwrite(displayQueue,&rotaryModel);
 }
#else
#if DIAL_STUDIO_UX
 if(displayQueue){
  if(pending||queryPending||dial.value!=actual)rotaryModel.contextKind=0;
  xQueueOverwrite(displayQueue,&rotaryModel);
 }
#endif
 dispatch();
#endif
 serviceRotaryMatrix();
#if DIAL_HANDOVER_UX
 lastObservation=Handover::observe(rotaryModel,rotary,millis(),ready()&&actualKnown,sensorHealth==ReportHardware::SensorHealth::Healthy,pending||queryPending||dial.value!=actual,simulated,dial.value,actual,dial.step);
#endif
#else
 dispatch();
#if DIAL_LCD
 serviceDisplay();
#endif
#endif
 delay(2);
}
