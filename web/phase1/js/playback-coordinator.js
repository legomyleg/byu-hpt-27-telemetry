// Advance the application once, then display precisely that time in every view.
export function createPlaybackCoordinator(state, views) {
  return {
    tick(seconds) {
      state.advance(seconds);
      const time = state.sampleTime;
      for (const {renderer, camera} of views) {
        renderer.setTime(time);
        camera.update(renderer.viewer.clock.currentTime);
        renderer.render();
      }
    },
  };
}
