
"use strict";

(function(){

const $=id=>document.getElementById(id);
const NS="http://www.w3.org/2000/svg";

const themes=[
    {
        bg:"#f5f1e8",fg:"#191919",
        muted:"#68655e",track:"#d9d4c9",
        border:"#b8b3a8",
        tones:[
            "#234bbe","#d5a018",
            "#c6372d","#23784b","#68655e"
        ]
    },
    {
        bg:"#0b0b0f",fg:"#f5f5f7",
        muted:"#b4b4b9",track:"#303036",
        border:"#55555c",
        tones:[
            "#7093ff","#f2cc45",
            "#ff645a","#53d384","#b4b4b9"
        ]
    },
    {
        bg:"#ffffff",fg:"#000000",
        muted:"#414141",track:"#bebebe",
        border:"#555555",
        tones:[
            "#0028aa","#7d5000",
            "#aa0000","#00642d","#414141"
        ]
    }
];

const measure=document.createElement("canvas")
    .getContext("2d");

function node(tag,attrs={},text){

    const el=document.createElementNS(NS,tag);

    for(const [k,v] of Object.entries(attrs)){
        el.setAttribute(k,String(v));
    }

    if(text!==undefined){
        el.textContent=text;
    }

    return el;
}

function add(parent,tag,attrs={},text){
    const el=node(tag,attrs,text);
    parent.append(el);
    return el;
}

function makeSVG(){
    return node("svg",{
        viewBox:"0 0 240 240",
        xmlns:NS,
        "aria-hidden":"true"
    });
}

function fittedText(
    svg,value,y,size,color,width,
    weight=400,spacing=0
){

    if(!value)return;

    value=String(value);

    const percent=/^(\d{1,3})%$/.exec(value);

    measure.font=
        `${weight} ${size}px Helvetica Neue,Arial`;

    let measured=measure.measureText(
        percent?percent[1]:value
    ).width;

    if(percent&&size>25){
        measure.font=
            `${weight} ${size*.48}px Arial`;
        measured+=measure.measureText("%").width;
    }

    measured+=Math.max(0,value.length-1)*spacing;

    const actual=size*Math.min(
        1,width/Math.max(measured,1)
    );

    const t=add(svg,"text",{
        x:120,y:y,
        fill:color,
        "font-size":actual,
        "font-weight":weight,
        "letter-spacing":spacing,
        "text-anchor":"middle",
        "font-family":"Helvetica Neue,Arial,sans-serif"
    });

    if(percent&&size>25){

        t.append(document.createTextNode(
            percent[1]
        ));

        add(t,"tspan",{
            "font-size":actual*.48,
            "letter-spacing":0
        },"%");

    }else{
        t.textContent=value;
    }
}

/*
 * Glyph enum values match WhiteUI::Glyph.
 * All glyph choices originate from the C++ View.
 */

function drawGlyph(svg,id,color,bars,p){

    const g=add(svg,"g",{
        transform:"translate(120 76)",
        fill:"none",
        stroke:color,
        "stroke-width":2.5,
        "stroke-linecap":"round",
        "stroke-linejoin":"round"
    });

    const path=d=>add(g,"path",{d});
    const circle=(r,x=0,y=0)=>
        add(g,"circle",{cx:x,cy:y,r});

    switch(id){

        case 0:
            break;

        case 1: // Check
            circle(16);
            path("M-9 0 L-3 7 L10 -7");
            break;

        case 2: // Sun
            circle(10);

            for(let a=0;a<360;a+=45){
                add(g,"path",{
                    d:"M0 -15 V-20",
                    transform:`rotate(${a})`
                });
            }
            break;

        case 3: // Moon
            add(g,"path",{
                d:"M5 -18 A18 18 0 1 0 17 8 A15 15 0 0 1 5 -18Z",
                fill:color,
                stroke:"none"
            });
            break;

        case 4: // Bars
            for(let i=0;i<5;i++){
                const h=7+i*6;
                add(g,"rect",{
                    x:-24+i*10,
                    y:15-h,
                    width:6,
                    height:h,
                    fill:i<bars?color:p.track,
                    stroke:"none"
                });
            }
            break;

        case 5: // Wifi
            path("M-22 -5 Q0 -24 22 -5");
            path("M-14 4 Q0 -9 14 4");
            path("M-5 12 Q0 7 5 12");
            add(g,"circle",{
                cx:0,cy:15,r:2.4,
                fill:color,stroke:"none"
            });
            break;

        case 6: // Warning
            path("M0 -19 L20 16 L-20 16 Z");
            path("M0 -7 V5");
            add(g,"circle",{
                cx:0,cy:10,r:1.8,
                fill:color,stroke:"none"
            });
            break;

        case 7: // Audio wave
            [8,19,32,19,8].forEach((h,i)=>{
                add(g,"line",{
                    x1:-22+i*11,
                    x2:-22+i*11,
                    y1:-h/2,
                    y2:h/2,
                    "stroke-width":4
                });
            });
            break;

        case 8: // Clock
            circle(16);
            path("M0 -10 V0 L8 6");
            break;

        case 9: { // Star
            const points=[];

            for(let i=0;i<10;i++){
                const a=(i*36-90)*Math.PI/180;
                const r=i%2?7:17;

                points.push(
                    `${r*Math.cos(a)},${r*Math.sin(a)}`
                );
            }

            add(g,"polygon",{
                points:points.join(" ")
            });

            break;
        }

        case 10: // Trend
            path("M-22 12 L-12 0 L-2 6 L10 -14 L22 -8");
            break;

        case 11: // Sensor
            add(g,"rect",{
                x:-13,y:-13,
                width:26,height:26,rx:2
            });

            for(let i=-8;i<=8;i+=8){
                path(`M${i} -18 V-13`);
                path(`M${i} 13 V18`);
                path(`M-18 ${i} H-13`);
                path(`M13 ${i} H18`);
            }

            circle(5);
            break;

        case 12: // Information
            circle(16);
            path("M0 -2 V9");
            add(g,"circle",{
                cx:0,cy:-8,r:1.8,
                fill:color,stroke:"none"
            });
            break;

        case 13: // Bauhaus logo
            add(g,"circle",{
                cx:-2,cy:0,r:16,
                stroke:"#234bbe",
                "stroke-width":6
            });

            add(g,"circle",{
                cx:-2,cy:0,r:6,
                fill:"#e0a719",
                stroke:"none"
            });

            add(g,"rect",{
                x:-2,y:-19,
                width:23,height:6,
                fill:"#c6372d",
                stroke:"none"
            });
            break;

        case 14: // Recommendation sliders
            [-10,0,10].forEach((y,i)=>{
                path(`M-22 ${y} H22`);

                add(g,"circle",{
                    cx:i===1?10:-8,
                    cy:y,r:4,
                    fill:color,
                    stroke:p.bg
                });
            });
            break;
    }
}

function drawGraph(svg,frame,p){

    add(svg,"path",{
        d:"M42 139 H198",
        fill:"none",
        stroke:p.track,
        "stroke-width":1
    });

    if(frame.samples.length<2){

        fittedText(
            svg,"NO HISTORY",
            121,11,p.muted,150
        );

        return;
    }

    const n=frame.samples.length;

    const points=frame.samples.map((v,i)=>{

        const x=44+152*i/(n-1);
        const y=136-38*v/4095;

        return [x,y];
    });

    add(svg,"polyline",{
        points:points.map(p=>p.join(",")).join(" "),
        fill:"none",
        stroke:p.tones[0],
        "stroke-width":1.7,
        "stroke-linecap":"round",
        "stroke-linejoin":"round"
    });

    points.forEach(([x,y])=>{
        add(svg,"circle",{
            cx:x,cy:y,r:1.6,
            fill:p.tones[0]
        });
    });
}

function renderFace(svg,frame,board=false){

    const p=themes[frame.theme]||themes[0];

    svg.replaceChildren();

    add(svg,"rect",{
        x:0,y:0,width:240,height:240,
        fill:p.bg
    });

    if(frame.blank)return;

    if(board){
        add(svg,"circle",{
            cx:120,cy:120,r:116,
            fill:p.bg,
            stroke:p.border,
            "stroke-width":2.5
        });
    }

    if(frame.ring){

        add(svg,"circle",{
            cx:120,cy:120,r:106,
            fill:"none",
            stroke:p.track,
            "stroke-width":3.4
        });

        const level=Math.max(
            0,Math.min(100,frame.gauge)
        );

        if(level>0){

            const ring={
                cx:120,cy:120,r:106,
                fill:"none",
                stroke:p.tones[frame.ringTone],
                "stroke-width":3.4,
                pathLength:100,
                transform:"rotate(-90 120 120)"
            };

            if(level<100){
                ring["stroke-dasharray"]=
                    `${level} ${100-level}`;
                ring["stroke-linecap"]="round";
            }

            add(svg,"circle",ring);
        }
    }

    fittedText(
        svg,frame.heading,
        42,10,p.fg,167,500,1.7
    );

    drawGlyph(
        svg,frame.glyph,
        p.tones[frame.tone],
        frame.bars,p
    );

    if(frame.graph){
        drawGraph(svg,frame,p);
    }else{

        const size=frame.large?48:36;

        fittedText(
            svg,frame.value,
            132,size,p.fg,184,550,-1.1
        );
    }

    fittedText(
        svg,frame.subtitle,
        153,9.6,p.fg,180,500,.45
    );

    fittedText(
        svg,frame.detail,
        166,8.7,p.muted,171,400,.25
    );

    add(svg,"path",{
        d:"M76 178 H164",
        stroke:p.track,
        "stroke-width":1
    });

    add(svg,"circle",{
        cx:120,cy:190,r:3.6,
        fill:p.tones[frame.footerTone]
    });

    fittedText(
        svg,frame.footer,
        207,8.7,p.fg,151,500,.25
    );
}

// ============================================================
// MAIN UI
// ============================================================

const lab=$("lab");

const panels=[...lab.children].filter(
    el=>el.classList.contains("panel")
);

if(panels.length!==6){
    throw Error("Unexpected original layout");
}

const [
    sender,receiver,environment,
    fault,settings,events
]=panels;

document.title="Accessible Dial — Bauhaus White";

document.querySelector("main > h1")
    .textContent="Simple. Intuitive. Accessible.";

document.querySelector(".notice").textContent=
    "White Edition · C++ 기반 가상 조명 제어 실험실. "+
    "모든 연결, 센서 및 물리 출력은 모의 환경입니다.";

const meta=document.querySelector(".meta");
meta.innerHTML=
    "BAUHAUS WHITE EDITION<br>"+
    "FIRMWARE-BASED VIRTUAL LAB<br>"+
    "VECTOR / HARDWARE";

const colors=document.createElement("div");
colors.className="ad-colors";

["#234bbe","#e0a719","#c6372d"].forEach(c=>{
    const s=document.createElement("span");
    s.style.background=c;
    colors.append(s);
});

meta.append(colors);

// ------------------------------------------------------------
// Reference gallery
// ------------------------------------------------------------

const board=document.createElement("section");
board.className="ad-board";

const boardTitle=document.createElement("h2");
boardTitle.textContent="UI REDESIGN CONCEPT";

const description=document.createElement("p");
description.className="small";
description.textContent=
    "원본 디자인 콘셉트의 8개 화면. "+
    "아래 예시는 실제 통신 상태가 아닌 정적 디자인 시안입니다.";

board.append(boardTitle,description);

const boardInner=document.createElement("div");
boardInner.className="ad-board-inner";

const aside=document.createElement("div");
aside.className="ad-board-aside";

aside.innerHTML=`
<div class="ad-board-motto">
    SIMPLE.<br>
    INTUITIVE.<br>
    ACCESSIBLE.
</div>
<hr>
<p>A smarter dial<br>for everyone.</p>
<div class="ad-board-decoration" aria-hidden="true"></div>
`;

const gallery=document.createElement("div");
gallery.className="ad-gallery";

boardInner.append(aside,gallery);
board.append(boardInner);
lab.append(board);

const defaults={
    theme:0,large:true,ring:false,
    gauge:0,ringTone:0,bars:5,
    graph:false,samples:[],blank:false,
    detail:""
};

const examples=[
    {
        label:"환경 인식",
        heading:"ENVIRONMENT",
        glyph:3,tone:1,footerTone:1,
        value:"DARK",
        subtitle:"LOW AMBIENT LIGHT",
        footer:"ENVIRONMENT"
    },
    {
        label:"정밀 조작",
        heading:"CONTROL MODE",
        glyph:4,tone:4,footerTone:0,
        value:"1%",
        subtitle:"PRECISION MODE",
        footer:"FINE ADJUSTMENT"
    },
    {
        label:"설정 완료",
        heading:"LIGHT",
        glyph:1,tone:3,footerTone:3,
        value:"75%",
        subtitle:"SETTING APPLIED",
        footer:"CONFIRMED"
    },
    {
        label:"정상 연결",
        heading:"CONNECTION",
        glyph:5,tone:0,footerTone:0,
        value:"SYNCED",
        subtitle:"STATE SYNCHRONIZED",
        footer:"CONNECTED"
    },
    {
        label:"장애 안내",
        heading:"SYSTEM",
        glyph:6,tone:2,footerTone:2,
        value:"NOT READY",
        subtitle:"CONTROL UNAVAILABLE",
        footer:"CHECK SYSTEM"
    },
    {
        label:"음향 피드백",
        heading:"AUDIO",
        glyph:7,tone:0,footerTone:0,
        value:"GUIDE",
        subtitle:"SOUND FEEDBACK",
        footer:"ACCESSIBILITY"
    },
    {
        label:"최대 밝기",
        heading:"LIGHT",
        glyph:0,tone:1,footerTone:1,
        value:"100%",
        subtitle:"UPPER LIMIT",
        footer:"MAXIMUM BRIGHTNESS",
        ring:true,gauge:100,ringTone:1
    },
    {
        label:"조작 모드 추천",
        heading:"RECOMMEND",
        glyph:2,tone:1,footerTone:0,
        value:"10%",
        subtitle:"NORMAL MODE",
        footer:"SUGGESTED STEP"
    }
];

examples.forEach(example=>{

    const fig=document.createElement("figure");
    fig.className="ad-example";

    const svg=makeSVG();

    renderFace(svg,{
        ...defaults,...example
    },true);

    svg.setAttribute(
        "aria-label",
        `${example.heading} ${example.value}`
    );

    svg.removeAttribute("aria-hidden");
    svg.setAttribute("role","img");

    const cap=document.createElement("figcaption");
    cap.textContent=example.label;

    fig.append(svg,cap);
    gallery.append(fig);
});

// Optional exact reference image supplied by the user.
if(window.AD_REFERENCE_AVAILABLE){

    const fig=document.createElement("figure");
    fig.className="ad-reference";

    const img=document.createElement("img");
    img.src="design-reference.png";
    img.alt="Accessible Dial original Bauhaus design board";
    img.loading="lazy";

    const cap=document.createElement("figcaption");
    cap.textContent="Original UI Redesign Concept";

    fig.append(img,cap);
    board.append(fig);
}

// ------------------------------------------------------------
// Tab navigation
// ------------------------------------------------------------

const groups=[
    [sender,receiver],
    [board],
    [settings],
    [environment,fault,events]
];

const tabs=document.createElement("nav");
tabs.className="ad-tabs";
tabs.setAttribute("aria-label","Main views");

const tabButtons=[
    "Control","Design Gallery","Settings","System Lab"
].map((name,i)=>{

    const button=document.createElement("button");

    button.type="button";
    button.textContent=name;
    button.onclick=()=>showTab(i);

    tabs.append(button);
    return button;
});

lab.before(tabs);

function showTab(index){

    groups.forEach((group,i)=>{

        group.forEach(el=>{
            el.hidden=i!==index;
        });

        tabButtons[i].setAttribute(
            "aria-pressed",
            String(index===i)
        );
    });
}

showTab(0);

// ------------------------------------------------------------
// Rotary control and dual presentation
// ------------------------------------------------------------

const canvas=$("lcd");

const dial=document.createElement("div");
dial.className="ad-dial";

const rotor=document.createElement("div");
rotor.className="ad-rotor";
rotor.tabIndex=0;

rotor.setAttribute("role","slider");
rotor.setAttribute(
    "aria-label","가상 다이얼 회전 각도"
);
rotor.setAttribute("aria-valuemin","0");
rotor.setAttribute("aria-valuemax","359.9");

const screen=document.createElement("div");
screen.className="ad-screen";

const svg=makeSVG();

canvas.before(dial);
dial.append(rotor,screen);
screen.append(canvas,svg);

const switcher=document.createElement("div");
switcher.className="ad-switch";

const studio=document.createElement("button");
const hardwareButton=document.createElement("button");

studio.type="button";
hardwareButton.type="button";

studio.textContent="Studio View";
hardwareButton.textContent="Hardware View";

switcher.append(studio,hardwareButton);

const displayNote=document.createElement("p");
displayNote.className="ad-device-note";

dial.after(switcher,displayNote);

let hardware=false;
let previous="";
let latestFrame=null;
let boot=false;
let failed=false;

function updateMode(){

    studio.setAttribute(
        "aria-pressed",String(!hardware)
    );

    hardwareButton.setAttribute(
        "aria-pressed",String(hardware)
    );

    const raw=hardware||boot||failed||!latestFrame;

    canvas.hidden=!raw;
    svg.style.display=raw?"none":"block";

    if(hardware){
        displayNote.textContent=
            "HARDWARE / NATIVE 240 × 240";
    }else if(failed){
        displayNote.textContent=
            "HARDWARE / SAFE FALLBACK";
    }else if(boot){
        displayNote.textContent=
            "HARDWARE / BOOT SCREEN";
    }else{
        displayNote.textContent=
            "STUDIO / FIRMWARE-DRIVEN VECTOR";
    }
}

studio.onclick=()=>{
    hardware=false;
    previous="";
    updateMode();
};

hardwareButton.onclick=()=>{
    hardware=true;
    updateMode();
};

updateMode();

// Called by the original simulation after C++ rendering.
window.adStudioPaint=function(engine,now,isBoot){

    try{

        boot=!!isBoot;
        failed=false;

        if(boot){
            updateMode();
            return;
        }

        const ptr=engine._web_view_data(now);

        const d=Array.from(
            new Int32Array(
                engine.HEAPU8.buffer,ptr,36
            )
        );

        const text=engine.UTF8ToString(
            engine._web_info()
        ).split("\n");

        if(
            text.length!==5||
            d[0]<0||d[0]>2||
            d[1]<0||d[1]>14||
            d[2]<0||d[2]>4||
            d[3]<0||d[3]>4||
            d[4]<0||d[4]>4||
            d[10]<0||d[10]>24
        ){
            throw Error("Invalid display metadata");
        }

        const frame={
            theme:d[0],
            glyph:d[1],
            tone:d[2],
            footerTone:d[3],
            ringTone:d[4],
            ring:!!d[5],
            gauge:d[6],
            bars:d[7],
            large:!!d[8],
            graph:!!d[9],
            blank:!!d[11],
            samples:d.slice(12,12+d[10]),
            heading:text[0],
            value:text[1],
            subtitle:text[2],
            detail:text[3],
            footer:text[4]
        };

        const key=JSON.stringify(frame);

        latestFrame=frame;

        if(key!==previous){

            renderFace(svg,frame);

            const p=themes[frame.theme];

            screen.style.borderColor=p.border;
            screen.style.background=p.bg;

            previous=key;
        }

        updateMode();

    }catch(err){

        failed=true;
        previous="";
        updateMode();

        console.error("Bauhaus presentation:",err);
    }
};

// Original angle input is reused, not reimplemented.
const angle=$("angle");
const angleText=$("angleText");

const normalize=a=>((a%360)+360)%360;

function syncRotor(){

    const n=Number(angle.value);

    rotor.style.setProperty(
        "--rotation",n+"deg"
    );

    rotor.setAttribute(
        "aria-valuenow",String(n)
    );
}

function sendAngle(a){

    angle.value=String(
        Math.round(normalize(a)*10)%3600/10
    );

    angle.dispatchEvent(
        new Event("input",{bubbles:true})
    );

    syncRotor();
}

function position(e){

    const r=dial.getBoundingClientRect();

    return Math.atan2(
        e.clientY-r.top-r.height/2,
        e.clientX-r.left-r.width/2
    )*180/Math.PI;
}

let pointer=null;
let previousAngle=0;
let accumulated=0;

rotor.addEventListener("pointerdown",e=>{

    if(pointer!==null||e.button!==0)return;

    const r=dial.getBoundingClientRect();

    const radius=Math.hypot(
        e.clientX-r.left-r.width/2,
        e.clientY-r.top-r.height/2
    );

    if(radius<r.width*.38)return;

    e.preventDefault();

    pointer=e.pointerId;
    previousAngle=position(e);
    accumulated=Number(angle.value);

    rotor.focus({preventScroll:true});
    rotor.setPointerCapture(pointer);

    sendAngle(accumulated);
});

rotor.addEventListener("pointermove",e=>{

    if(e.pointerId!==pointer)return;

    const next=position(e);

    const delta=
        normalize(next-previousAngle+180)-180;

    previousAngle=next;
    accumulated=normalize(accumulated+delta);

    sendAngle(accumulated);
});

["pointerup","pointercancel","lostpointercapture"]
.forEach(name=>{

    rotor.addEventListener(name,e=>{
        if(e.pointerId===pointer){
            pointer=null;
        }
    });
});

rotor.addEventListener("keydown",e=>{

    const dir={
        ArrowUp:1,ArrowRight:1,
        ArrowDown:-1,ArrowLeft:-1
    }[e.key];

    if(!dir)return;

    e.preventDefault();

    const step=Number($("step").value);
    const unit=step===1?3.6:30;

    sendAngle(Number(angle.value));
    sendAngle(Number(angle.value)+dir*unit);
});

angle.addEventListener("input",syncRotor);

new MutationObserver(syncRotor).observe(angleText,{
    childList:true,
    subtree:true,
    characterData:true
});

syncRotor();

// ------------------------------------------------------------
// Original diagnostics retained
// ------------------------------------------------------------

const details=document.createElement("details");
details.className="ad-details";

const summary=document.createElement("summary");
summary.textContent="원본 LCD 문구 및 정밀 각도 입력";

details.append(
    summary,
    $("screenText"),
    angleText.parentElement,
    angle
);

sender.append(details);

const receiverBody=document.createElement("div");
receiverBody.className="ad-receiver";

$("matrix").before(receiverBody);
receiverBody.append($("matrix"));

const status=document.createElement("div");
status.className="ad-status";

$("page").parentElement.before(status);

function syncStatus(){

    const state=$("transport")
        .textContent.split(" · ")[0];

    status.dataset.state=state;

    status.textContent="VIRTUAL / "+state;
}

new MutationObserver(syncStatus).observe(
    $("transport"),{
        childList:true,
        subtree:true,
        characterData:true
    }
);

syncStatus();

const autoLabel=$("automatic").closest("label");
const autoNotice=autoLabel.nextElementSibling;

fault.append(autoLabel);

if(autoNotice&&autoNotice.tagName==="P"){
    fault.append(autoNotice);
}

fault.append($("matrixOK").closest("label"));

// Reflect the engine's request on the brightness slider.
const brightness=$("brightness");

function syncBrightness(){

    if(document.activeElement===brightness)return;

    const value=parseFloat(
        $("desired").textContent
    );

    if(Number.isFinite(value)){
        brightness.value=String(value);
    }
}

new MutationObserver(syncBrightness).observe(
    $("desired"),{
        childList:true,
        subtree:true,
        characterData:true
    }
);

brightness.addEventListener(
    "blur",syncBrightness
);

console.log("Bauhaus White UI initialized");

})();
