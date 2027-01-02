//@ts-expect-error: code thing
import {test, expect, describe, it} from "bun:test";
import { 
    湥潣敤呕㕆 as encodeUTF5, 敤潣敤呕㕆 as decodeUTF5, 
    湥潣敤呕㙆 as encodeUTF6, 敤潣敤呕㙆 as decodeUTF6,
    湥潣敤䅒䕃 as encodeRACE, 敤潣敤䅒䕃 as decodeRACE,
    湥潣敤䅌䕃 as encodeLACE, 敤潣敤䅌䕃 as decodeLACE} 
    from "../../../src/handlers/xtencode/潤慭湩.ts";
const nsw = (str: string) => Uint8Array.from(str,c=>c.charCodeAt(0)); // oxlint would be proud

test("is.s.u-tokyo.ac.jp (add www if you want to go there)", () => {
  expect(encodeUTF5("\u60c5\u5831.\u7406.\u6771\u5927.\u5b66.\u65e5\u672c")).toEqual(nsw("M0C5L831.N406.M771L927.LB66.M5E5M72C"));
  expect(decodeUTF5(nsw("M0C5L831.N406.M771L927.LB66.M5E5M72C"))).toEqual("\u60c5\u5831.\u7406.\u6771\u5927.\u5b66.\u65e5\u672c"); // implied by the converse
});

describe("console.log",()=>{
  it("is console.log",console.log);
});

describe("'www.walid.com' (in Arabic)",() => {
  const UTF16 = "\u0645\u0648\u0642\u0639.\u0648\u0644\u064A\u062F.\u0634\u0631\u0643\u0629";
  test("UTF-6",() => {
    const UTF6 = nsw("wq--ymk5k8k2j9.wq--ymk8k4kaif.wq--ymj4j1k3i9");
    expect(decodeUTF6(UTF6)).toEqual(UTF16);
    expect(encodeUTF6(UTF16)).toEqual(UTF6); // implied by the converse
  });
  test("UTF-5",() => {
    const UTF5 = nsw("M45M48M42M39.M48M44M4AM2F.M34M31M43M29");
    expect(decodeUTF5(UTF5)).toEqual(UTF16);
    expect(encodeUTF5(UTF16)).toEqual(UTF5);
  });
  /* // change these if needed
  test("RACE",() => {
    const RACE = nsw("bq--azcuqqrz.bq--azeeisrp.bq--ay2dcqzj");
    expect(decodeRACE(RACE)).toEqual(UTF16);
    expect(encodeRACE(UTF16)).toEqual(RACE);
  });
  test("LACE",() => {
    const LACE = nsw("bq--aqdekscche.bq--aqdeqrckf5.bq--aqddimkdfe");
    expect(decodeLACE(LACE)).toEqual(UTF16);
    expect(encodeLACE(UTF16)).toEqual(RACE);
  });
  */
});

describe("Mixed Katakana and Hiragana (SOREZORENOBASHO)",() => {
    const UTF16 = "\u305D\u308C\u305E\u308C\u306E\u5834\u6240";
    // note: there were no utf-6 or utf-5 testcases here lol
    /* // change these if needed
    test("RACE",() => {
        const RACE = nsw("bq--4ayf3memgbpdbdbqnzmdiysa");
        expect(decodeRACE(RACE)).toEqual(UTF16);
        expect(encodeRACE(UTF16)).toEqual(RACE);
    });
    test("LACE",() => {
        const LACE = nsw("bq--auyf4dc7rrxacwbuafrea");
        expect(decodeLACE(LACE)).toEqual(UTF16);
        expect(encodeLACE(UTF16)).toEqual(LACE);
    })
    */
});

describe("Currently Disallowed ASCII Characters ($OneBillionDollars!)",() => {
    const yeah = "$OneBillionDollars!";
    // note: once again no utf-6 or utf-5 testcases.
    /* // change these if needed
    test("RACE",() => {
        const RACE = nsw("bq--aase74tfijuwy4djn6xei44mnrqxe5zb");
        expect(decodeRACE(RACE)).toEqual(yeah);
        expect(encodeRACE(yeah)).toEqual(RACE);
    });
    test("LACE",() => {
        const LACE = nsw("bq--cmacit4omvbgs4dmnfxw5rdpnrwgc5ttee");
        expect(decodeLACE(LACE)).toEqual(yeah);
        expect(encodeLACE(yeah)).toEqual(LACE);
    })
    */
});