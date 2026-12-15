export default function Navbar({ title, onBack }) {
  return (
    <header className="topbar">
      <button className="brand" onClick={onBack} aria-label="Volver al menú">
        <span className="brand-mark">A<span>2</span></span>
        <span>ALGORÍTMICA <b>II</b></span>
      </button>
      <div className="module-name"><span className="live-dot" /> Módulo activo <strong>{title}</strong></div>
      <button className="back-button" onClick={onBack}>← Volver al Menú</button>
    </header>
  )
}
