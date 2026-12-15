import { useEffect, useMemo, useState } from 'react'
import Navbar from '../components/Navbar.jsx'

export default function Antennas5GView({ onBack }) {
  const [roadLength, setRoadLength] = useState(100)
  const [houseCount, setHouseCount] = useState(5)
  const [locations, setLocations] = useState(['10', '28', '46', '67', '88'])
  const [antennaCount, setAntennaCount] = useState(2)
  const [steps, setSteps] = useState([])
  const [step, setStep] = useState(0)
  const [playing, setPlaying] = useState(false)
  const [loading, setLoading] = useState(false)
  const [optimalRadius, setOptimalRadius] = useState(null)
  const [message, setMessage] = useState('Completa los datos y presiona Play')

  const current = steps[step]
  const covered = useMemo(() => new Set(current?.antennas?.flatMap((antenna) => antenna.covered) ?? []), [current])
  const uncovered = useMemo(() => new Set(current?.uncovered ?? []), [current])
  const validLocations = locations.length === houseCount && locations.every((value) => value !== '' && Number.isInteger(Number(value)) && Number(value) >= 0 && Number(value) <= roadLength)
  const ready = roadLength > 0 && houseCount > 0 && validLocations
  const toSvgX = (km) => 5 + (km / roadLength) * 90

  useEffect(() => {
    if (!playing || !steps.length) return undefined
    const timer = setInterval(() => setStep((value) => {
      if (value >= steps.length - 1) { setPlaying(false); return value }
      return value + 1
    }), 1000)
    return () => clearInterval(timer)
  }, [playing, steps.length])

  const updateHouseCount = (event) => {
    const count = Math.max(1, Math.min(30, Math.trunc(Number(event.target.value) || 1)))
    setHouseCount(count)
    setLocations((currentLocations) => Array.from({ length: count }, (_, index) => currentLocations[index] ?? ''))
    setSteps([]); setOptimalRadius(null); setPlaying(false)
  }
  const updateRoadLength = (event) => {
    const length = Math.max(1, Math.min(1000, Math.trunc(Number(event.target.value) || 1)))
    setRoadLength(length); setSteps([]); setOptimalRadius(null); setPlaying(false)
  }
  const updateLocation = (index, value) => {
    const integerValue = value === '' ? '' : String(Math.trunc(Number(value)))
    setLocations((currentLocations) => currentLocations.map((location, locationIndex) => locationIndex === index ? integerValue : location))
    setSteps([]); setOptimalRadius(null); setPlaying(false)
  }
  const runSimulation = async () => {
    if (!ready) { setMessage('Revisa la longitud, el número de casas y sus ubicaciones enteras'); return false }
    setLoading(true); setPlaying(false)
    try {
      const sortedLocations = locations.map(Number).sort((a, b) => a - b)
      setLocations(sortedLocations.map((location) => String(location)))
      const input = `${antennaCount} ${sortedLocations.length}\n${sortedLocations.join(' ')}\n`
      const response = await fetch('/api/antennas', { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify({ input }) })
      const result = await response.json()
      if (!response.ok) throw new Error(result.error || 'Error ejecutando el algoritmo C++')
      setSteps(result.steps ?? []); setStep(0); setOptimalRadius(result.optimalRadius ?? 0); setMessage('Simulación lista')
      return true
    } catch (error) { setMessage(error.message); return false } finally { setLoading(false) }
  }
  const play = async () => {
    if (playing) return setPlaying(false)
    if (steps.length && step < steps.length - 1) return setPlaying(true)
    if (await runSimulation()) setPlaying(true)
  }

  return <div className="app-shell">
    <Navbar title="Cobertura de Antenas 5G" onBack={onBack} />
    <div className="workspace road-workspace minimal-road-workspace">
      <aside className="control-panel road-controls">
        <span className="eyebrow teal-text">EJERCICIO 02 / CARRETERA 1D</span>
        <h1>Cobertura<br /><span>en carretera</span></h1>
        <p className="panel-description">Introduce los datos y reproduce la búsqueda del radio mínimo.</p>
        <div className="minimum-radius-card"><span>RADIO MÍNIMO</span><strong>{optimalRadius === null ? '—' : `${optimalRadius.toFixed(2)} km`}</strong></div>
        <label className="field-label">Largo de la carretera (km)<input type="number" min="1" max="1000" step="1" value={roadLength} onChange={updateRoadLength} /></label>
        <label className="field-label">Número de casas<input type="number" min="1" max="30" step="1" value={houseCount} onChange={updateHouseCount} /></label>
        <div className="location-list"><span className="locations-title">Ubicación de cada casa (km)</span>{locations.map((location, index) => <label key={index}>Casa {index + 1}<input type="number" min="0" max={roadLength} step="1" value={location} placeholder="km entero" onChange={(event) => updateLocation(index, event.target.value)} /></label>)}</div>
        <label className="field-label">Máximo de antenas <strong className="range-value">{antennaCount}</strong><input className="antenna-range" type="range" min="1" max="8" value={antennaCount} onChange={(event) => { setAntennaCount(Number(event.target.value)); setSteps([]); setOptimalRadius(null); setPlaying(false) }} /></label>
        <button className="single-play-button" disabled={!ready || loading} onClick={play}>{loading ? 'Calculando…' : playing ? 'Ⅱ Pausa' : '▶ Play'}</button>
        <p className="road-message minimal-message">{message}</p>
      </aside>
      <section className="canvas-panel road-canvas">
        <div className="canvas-heading"><div><span className="eyebrow">BÚSQUEDA BINARIA DEL RADIO</span><h2>{current ? `check(R) · ${current.success ? 'éxito' : 'fallo'}` : 'Carretera de cobertura'}</h2></div><span className={`step-chip ${current?.success ? 'success-chip' : 'teal-chip'}`}>{current ? `PASO ${step + 1} / ${steps.length}` : 'SIN SIMULACIÓN'}</span></div>
        <div className="binary-bar road-binary"><div><small>LOW</small><strong>{(current?.low ?? 0).toFixed(2)} km</strong></div><div className="binary-mid"><small>MID = R</small><strong>{(current?.mid ?? 0).toFixed(2)} km</strong></div><div><small>HIGH</small><strong>{(current?.high ?? 0).toFixed(2)} km</strong></div><div className={`check-state ${current?.success ? 'ok' : current ? 'fail' : ''}`}>{current ? (current.success ? '✓ high = mid' : '✕ low = mid') : 'Presiona Play'}</div></div>
        <div className="svg-stage road-stage minimal-road-stage"><svg viewBox="0 0 100 110" role="img" aria-label="Carretera configurada por el usuario"><line className="road-base" x1="5" y1="61" x2="95" y2="61" />{[0, .2, .4, .6, .8, 1].map((fraction) => { const km = roadLength * fraction; return <g key={fraction}><line className="road-tick" x1={toSvgX(km)} y1="57" x2={toSvgX(km)} y2="65" /><text className="road-label" x={toSvgX(km)} y="76" textAnchor="middle">{km % 1 === 0 ? km : km.toFixed(1)}</text></g> })}{current?.antennas?.map((antenna, index) => <g className="road-coverage" key={`${step}-${index}`}><rect x={toSvgX(Math.max(0, antenna.start))} y="51" width={toSvgX(Math.min(roadLength, antenna.end)) - toSvgX(Math.max(0, antenna.start))} height="20" rx="3" /><line x1={toSvgX(antenna.pos)} y1="43" x2={toSvgX(antenna.pos)} y2="69" /><path d={`M${toSvgX(antenna.pos) - 2.5} 43 L${toSvgX(antenna.pos)} 38 L${toSvgX(antenna.pos) + 2.5} 43`} /></g>)}{locations.map((location, index) => { const km = Number(location); return <g className={`road-home ${covered.has(index) ? 'covered' : ''} ${uncovered.has(index) ? 'uncovered' : ''}`} key={index}><circle cx={toSvgX(km || 0)} cy="61" r="2.4" /><text x={toSvgX(km || 0)} y="49" textAnchor="middle">{index + 1}</text></g> })}</svg><div className="road-axis-label"><span>0 KM</span><span>CARRETERA · {roadLength} KM</span><span>{roadLength} KM</span></div><div className="map-caption road-legend"><span><i className="legend-dot teal-dot" /> Casa cubierta</span><span><i className="legend-dot red-dot" /> Sin señal</span><span><i className="antenna-legend" /> Antena</span></div></div>
      </section>
    </div>
  </div>
}
