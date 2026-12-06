export function createFlightState(records) {
  const start = records[0].timestamp;
  const duration = records.at(-1).timestamp - start;
  let elapsed = 0;
  let playing = false;
  return {
    records,
    getStatus: () => ({elapsed, duration, playing}),
    get sampleTime() { return start + elapsed; },
    play() { if (elapsed >= duration) elapsed = 0; playing = duration > 0; },
    pause() { playing = false; },
    restart() { elapsed = 0; playing = duration > 0; },
    advance(seconds) {
      if (!Number.isFinite(seconds) || seconds < 0) return;
      if (playing) elapsed = Math.min(duration, elapsed + seconds);
      if (elapsed >= duration) playing = false;
    },
  };
}
