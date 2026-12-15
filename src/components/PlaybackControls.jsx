import { useEffect, useState } from 'react'

export default function PlaybackControls({ total = 1, currentStep = 1, onStepChange, onReset }) {
  const [step, setStep] = useState(currentStep)
  const [playing, setPlaying] = useState(false)
  const [speed, setSpeed] = useState(1)
  useEffect(() => setStep(currentStep), [currentStep])
  useEffect(() => {
    if (!playing) return undefined
    const timer = setInterval(() => setStep((value) => {
      const next = value >= total ? 1 : value + 1
      onStepChange?.(next)
      return next
    }), 1200 / speed)
    return () => clearInterval(timer)
  }, [playing, speed, total, onStepChange])
  const changeStep = (next) => { setStep(next); onStepChange?.(next) }
  const reset = () => { setPlaying(false); changeStep(1); onReset?.() }
  return <div className="playback">
    <div className="playback-actions">
      <button onClick={reset}>↺ <span>Reiniciar</span></button>
      <button onClick={() => changeStep(Math.max(1, step - 1))}>‹ <span>Paso Anterior</span></button>
      <button className="play-button" onClick={() => setPlaying((value) => !value)}>{playing ? 'Ⅱ' : '▶'} <span>{playing ? 'Pausa' : 'Play'}</span></button>
      <button onClick={() => changeStep(Math.min(total, step + 1))}>› <span>Paso Siguiente</span></button>
    </div>
    <div className="playback-progress"><strong>Paso {step} <small>de {total}</small></strong><div className="progress-track"><span style={{ width: `${(step / total) * 100}%` }} /></div></div>
    <label className="speed-control">Velocidad <input type="range" min="0.5" max="2" step="0.5" value={speed} onChange={(event) => setSpeed(Number(event.target.value))} /><span>{speed}×</span></label>
  </div>
}
