import test from 'node:test';
import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
// Data URLs let these browser modules run without changing repository package settings.
async function moduleUrl(path, rewrite = source => source) {
  const source = await readFile(new URL(path, import.meta.url), 'utf8');
  return `data:text/javascript;base64,${Buffer.from(rewrite(source)).toString('base64')}`;
}
const load = async path => import(await moduleUrl(path));
const flightDataUrl = await moduleUrl('../js/flight-data.js');
const {createLiveReceiver, createRecordingFeed, createSimulatedLink} = await import(await moduleUrl('../js/live-feed.js', source => source.replace('./flight-data.js', flightDataUrl)));
const {validateFlightData} = await load('../js/flight-data.js');
const {createFlightState} = await load('../js/flight-state.js');
const {createPlaybackCoordinator} = await load('../js/playback-coordinator.js');
const {createHostBridge} = await load('../js/host-bridge.js');
const sample = timestamp => ({timestamp, latitude: 32, longitude: -106, altitude: 1400, qw: 1, qx: 0, qy: 0, qz: 0});
test('recording continues through a link outage and resumes at a fresh timestamp', async () => {
  const fixtureUrl = new URL('../../../tests/fixtures/trajectories/escalante_spaceport_geodetic.json', import.meta.url);
  const records = JSON.parse(await readFile(fixtureUrl, 'utf8'));
  let time = 0, pending;
  const receiver = createLiveReceiver({now: () => time, onSample() {}});
  const link = createSimulatedLink(receiver);
  const feed = createRecordingFeed(records, {
    now: () => time,
    schedule(run) { pending = run; },
    onSample: sample => link.deliver(sample),
    onStop: () => receiver.stop(),
  });
  feed.play();
  time = 5000;
  pending();
  const held = receiver.latest;
  link.setConnected(false);
  time = 10000;
  pending();
  assert.equal(receiver.latest, held);
  assert.equal(receiver.getStatus().connection, 'stale');
  assert.ok(feed.running && link.dropped > 0);
  link.setConnected(true);
  assert.equal(receiver.getStatus().connection, 'stale');
  time = 11000;
  pending();
  assert.ok(receiver.latest.timestamp > 10);
  assert.equal(receiver.getStatus().connection, 'receiving');
  time = 100000;
  pending();
  assert.equal(receiver.latest.timestamp, records.at(-1).timestamp);
  assert.equal(receiver.getStatus().connection, 'stale');
  assert.equal(receiver.getStatus().accepted + link.dropped, records.length);
});
test('live receiver holds the last valid sample when stale and recovers on fresh data', () => {
  let time = 0;
  const seen = [];
  const receiver = createLiveReceiver({onSample: s => seen.push(s.timestamp), now: () => time});
  assert.equal(receiver.getStatus().connection, 'waiting');
  assert.equal(receiver.receive(sample(1)), true);
  assert.equal(receiver.receive(sample(1)), false);
  assert.equal(receiver.receive(sample(0)), false);
  assert.equal(receiver.receive({...sample(2), qw: 0}), false);
  time = 2000;
  assert.equal(receiver.getStatus().connection, 'stale');
  assert.equal(receiver.latest.timestamp, 1);
  receiver.receive(sample(2));
  assert.equal(receiver.getStatus().connection, 'receiving');
  receiver.stop();
  assert.equal(receiver.getStatus().connection, 'stale');
  assert.deepEqual(seen, [1, 2]);
});
test('simulator delivers at recorded intervals, resumes and stops at the end', () => {
  let time = 0, next, stops = 0;
  const seen = [];
  const feed = createRecordingFeed([sample(5), sample(5.25), sample(6)], {
    onSample: s => seen.push(s.timestamp), onStop: () => stops++,
    now: () => time, schedule: (run, delay) => { next = {run, delay}; }, cancel: () => { next = undefined; },
  });
  feed.play();
  assert.deepEqual(seen, [5]);
  assert.equal(next.delay, 250);
  time = 100; feed.pause();
  assert.equal(next, undefined);
  time = 1000; feed.play();
  assert.equal(next.delay, 150);
  time = 1150; next.run();
  assert.deepEqual(seen, [5, 5.25]);
  time = 1900; next.run();
  assert.deepEqual(seen, [5, 5.25, 6]);
  assert.equal(feed.ended, true);
  assert.equal(stops, 2);
  feed.reset(); feed.play();
  assert.equal(seen.at(-1), 5);
});
test('validation rejects duplicate, late, nonfinite and invalid attitude data', () => {
  for (const records of [[], [sample(1),sample(1)], [sample(2),sample(1)], [{...sample(0),altitude:NaN}], [{...sample(0),qw:0}]]) {
    assert.throws(() => validateFlightData(records));
  }
});
test('validation preserves input and real recording passes', async () => {
  const records = [sample(0),sample(2)], before = structuredClone(records);
  const output = validateFlightData(records);
  assert.deepEqual(records, before); assert.notEqual(output[0], records[0]);
  const fixture = JSON.parse(await readFile(new URL('../../../tests/fixtures/trajectories/escalante_spaceport_geodetic.json', import.meta.url), 'utf8'));
  assert.equal(validateFlightData(fixture).length, fixture.length);
});
test('single authoritative clock handles play pause restart and end', () => {
  const state = createFlightState([sample(5),sample(15)]);
  state.advance(2); assert.equal(state.sampleTime, 5);
  state.play(); state.advance(3); assert.equal(state.sampleTime, 8);
  state.pause(); state.advance(10); assert.equal(state.sampleTime, 8);
  state.play(); state.advance(100); assert.deepEqual(state.getStatus(), {elapsed:10,duration:10,playing:false});
  state.restart(); assert.deepEqual(state.getStatus(), {elapsed:0,duration:10,playing:true});
});
test('four views receive one shared time and advance the flight only once', () => {
  const state = createFlightState([sample(0), sample(10)]);
  const shown = [], clocks = [];
  const views = Array.from({length:4}, (_, index) => {
    const clock = {currentTime:0};
    return {renderer: {viewer: {clock}, setTime(t) { clock.currentTime = t; }, render() { shown[index] = clock.currentTime; }}, camera: {update(t) { clocks[index] = t; }}};
  });
  const coordinator = createPlaybackCoordinator(state, views);
  state.play(); coordinator.tick(2);
  assert.deepEqual(shown, [2,2,2,2]); assert.deepEqual(clocks, shown);
  state.pause(); coordinator.tick(3); assert.deepEqual(shown, [2,2,2,2]);
  state.restart(); coordinator.tick(0); assert.deepEqual(shown, [0,0,0,0]);
  coordinator.tick(50); assert.deepEqual(shown, [10,10,10,10]); assert.equal(state.getStatus().playing, false);
});
test('embedding bridge verifies sender and version and correlates command replies', () => {
  const priorWindow = globalThis.window;
  const sent = [];
  let receive, calls = 0, removed = false;
  const parent = {postMessage(message, origin) { sent.push({message,origin}); }};
  globalThis.window = {parent,addEventListener(type, listener) { receive = listener; },removeEventListener(type, listener) { removed = listener === receive; }};
  try {
    const bridge = createHostBridge('http://localhost:8000', payload => {
      calls++;
      if (payload.action === 'bad') throw new Error('Invalid command');
      return {ready:true};
    }, () => ({ready:true}));
    const data = {protocol:'hpt-cesium',version:1,type:'command',id:'test-1',payload:{action:'status'}};
    const event = {origin:'http://localhost:8000',source:parent,data};
    receive({...event,origin:'https://untrusted.example'});
    receive({...event,source:{}});
    receive({...event,data:{...data,version:2}});
    assert.equal(calls,0);
    receive(event);
    assert.equal(sent.at(-1).message.type,'accepted');
    assert.equal(sent.at(-1).message.id,'test-1');
    assert.equal(sent.at(-1).origin,'http://localhost:8000');
    receive({...event,data:{...data,id:'test-2',payload:{action:'bad'}}});
    assert.equal(sent.at(-1).message.type,'rejected');
    assert.equal(sent.at(-1).message.id,'test-2');
    bridge.destroy(); assert.equal(removed,true);
  } finally { if (priorWindow === undefined) delete globalThis.window; else globalThis.window = priorWindow; }
});
