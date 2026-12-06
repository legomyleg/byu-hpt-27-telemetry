import {validateFlightSample} from './flight-data.js';

// Model a transport outage: the producer keeps running while delivery is cut.
export function createSimulatedLink(receiver) {
  let connected = true, dropped = 0;
  return {
    get connected() { return connected; },
    get dropped() { return dropped; },
    deliver(sample) {
      if (connected) receiver.receive(sample);
      else dropped++;
    },
    setConnected(value) {
      connected = value;
      if (!connected) receiver.stop();
    },
    reset() {
      connected = true;
      dropped = 0;
    },
  };
}

// Both the simulated producer and the HTTP stream feed this receiver.
// Sample timestamps order the flight. Local arrival time measures freshness.
export function createLiveReceiver({onSample, now = () => performance.now(), staleAfterMs = 2000}) {
  let latest, receivedAt, stopped = true, accepted = 0, rejected = 0;
  return {
    receive(record) {
      let sample;
      try {
        sample = validateFlightSample(record, latest?.timestamp);
      } catch {
        rejected++;
        return false;
      }
      onSample(sample);
      latest = sample;
      receivedAt = now();
      accepted++;
      stopped = false;
      return true;
    },
    // Keep the last valid sample for all four views during an interruption.
    stop() { stopped = true; },
    reset() {
      latest = receivedAt = undefined;
      stopped = true;
      accepted = rejected = 0;
    },
    get latest() { return latest; },
    getStatus() {
      const ageMs = latest ? now() - receivedAt : null;
      let connection = 'waiting';
      if (latest) {
        connection = stopped || ageMs >= staleAfterMs ? 'stale' : 'receiving';
      }
      return {connection, ageMs, accepted, rejected};
    },
  };
}

export function createRecordingFeed(records, {onSample, onStop, now = () => performance.now(), schedule = setTimeout, cancel = clearTimeout}) {
  const start = records[0].timestamp;
  let index = 0, elapsed = 0, startedAt, timer;
  let running = false;
  function pump() {
    timer = undefined;
    if (!running) return;
    const due = now() - startedAt;
    while (index < records.length && (records[index].timestamp - start) * 1000 <= due) {
      onSample(records[index++]);
    }
    if (index === records.length) {
      running = false;
      onStop();
      return;
    }
    const nextAt = startedAt + (records[index].timestamp - start) * 1000;
    timer = schedule(pump, Math.max(1, nextAt - now()));
  }
  function pause() {
    if (!running) return;
    elapsed = now() - startedAt;
    running = false;
    cancel(timer);
    timer = undefined;
    onStop();
  }
  return {
    get running() { return running; },
    get ended() { return index === records.length; },
    play() {
      if (running || index === records.length) return;
      startedAt = now() - elapsed;
      running = true;
      pump();
    },
    pause,
    reset() {
      pause();
      index = 0;
      elapsed = 0;
    },
  };
}
