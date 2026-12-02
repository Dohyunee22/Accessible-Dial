
const assert=require("node:assert/strict");
const create=require(process.argv[2]);

(async()=>{
    const e=await create();

    assert.equal(e._web_selftest(),1656);
    console.log("PASS: Original 1656 engine checks");

    const read=t=>{
        const p=e._web_view_data(t);
        return Array.from(
            new Int32Array(e.HEAPU8.buffer,p,36)
        );
    };

    e._web_reset();

    let checks=0;

    e._web_snapshot(
        2,75,75,1,0,1,100,2048,1,0,0
    );

    for(let theme=0;theme<3;theme++){

        e._web_action(4+theme,0,100);

        for(let page=0;page<13;page++){

            e._web_action(3,page,100);
            e._web_render(100);

            const d=read(100);

            assert.equal(e._web_page(),page);
            assert.equal(d[0],theme);

            assert.ok(d[1]>=0&&d[1]<=14);
            assert.ok(d[2]>=0&&d[2]<=4);
            assert.ok(d[3]>=0&&d[3]<=4);
            assert.ok(d[4]>=0&&d[4]<=4);
            assert.ok(d[10]>=0&&d[10]<=24);

            const text=e.UTF8ToString(
                e._web_info()
            ).split("\n");

            assert.equal(text.length,5);

            if(page===0){
                assert.equal(d[5],1);
                assert.equal(d[6],75);
                assert.equal(text[1],"75%");
            }

            checks++;
        }
    }

    e._web_snapshot(
        1,75,80,1,0,1,200,2048,2,0,0
    );

    let d=read(200);

    assert.equal(d[5],1);
    assert.equal(d[6],75);
    assert.equal(d[4],1);
    checks++;

    e._web_snapshot(
        0,-1,-1,1,0,1,300,-1,3,0,0
    );

    d=read(300);

    assert.equal(d[5],0);
    assert.equal(d[1],6);
    checks++;

    e._web_snapshot(
        3,75,75,1,0,1,400,-1,4,0,0
    );

    d=read(400);

    assert.equal(d[1],12);
    assert.equal(d[2],4);
    assert.equal(d[3],1);
    checks++;

    console.log("PASS: View metadata cases",checks);
    console.log("ALL ENGINE TESTS PASSED");

})().catch(error=>{
    console.error(error);
    process.exit(1);
});
