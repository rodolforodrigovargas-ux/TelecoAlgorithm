const exercises = [
  { id: 'union', number: '01', eyebrow: 'Conectividad', title: 'Redes Eléctricas y Percolación', detail: 'Union-Find', icon: '⌘', color: 'violet' },
  { id: 'antennas', number: '02', eyebrow: 'Optimización', title: 'Cobertura de Antenas 5G', detail: 'Búsqueda Binaria + Greedy', icon: '◉', color: 'teal' },
  { id: 'gps', number: '03', eyebrow: 'Ruteo dinámico', title: 'Navegación GPS con Tráfico Dinámico', detail: 'Dijkstra / A*', icon: '⌖', color: 'orange' },
]

export default function HomeMenu({ onSelect }) {
  return <main className="home-shell">
    <div className="home-orbit orbit-one" /><div className="home-orbit orbit-two" />
    <div className="home-content">
      <div className="home-kicker"><span className="spark">✦</span> LABORATORIO INTERACTIVO <span className="semester">2024 — 2025</span></div>
      <h1>Proyecto Final <em>—</em><br /><span>Algorítmica II</span></h1>
      <p className="home-intro">Explora, visualiza y comprende algoritmos fundamentales<br />a través de experimentos paso a paso.</p>
      <section className="exercise-grid">{exercises.map((exercise) => <button className={`exercise-card ${exercise.color}`} key={exercise.id} onClick={() => onSelect(exercise.id)}>
        <div className="card-top"><span className="card-number">{exercise.number}</span><span className="card-icon">{exercise.icon}</span></div>
        <div className="card-copy"><span className="eyebrow">{exercise.eyebrow}</span><h2>{exercise.title}</h2><p>{exercise.detail}</p></div><span className="card-arrow">↗</span>
      </button>)}</section>
      <footer className="home-footer"><span><i /> 3 módulos disponibles</span><span>UNIVERSIDAD · CIENCIAS DE LA COMPUTACIÓN</span></footer>
    </div>
  </main>
}
