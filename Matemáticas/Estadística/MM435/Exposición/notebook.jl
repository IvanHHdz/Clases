### A Pluto.jl notebook ###
# v0.20.17

using Markdown
using InteractiveUtils

# ╔═╡ ff531fc6-5c0d-495c-862f-e3fda24923cd
using Random

# ╔═╡ 1b793f1a-bf8c-4b98-8371-fd43048d1fd5
md"""
En una planta industrial, los motores electricos fallan según un proceso de Poisson con tasa de $6$ fallas por hora. Hay un único técnico que los repara, uno a la vez y en orden de falla, con un tiempo de reparación exponencial de tasa $8$ reparaciones por hora. Cada motor fuera de servicio genera pérdidas de producción de $10$ dolares por hora.

1. Verificar estabilidad.
2. Probabilidad de que el técnico esté desocupado y la probabilidad de que haya al menos $3$ motores fuera de servicio.
3. Número promedio de motores fuera de servicio y en espera de reparación.
4. Tiempo promedio que un motor está fuera de servicio y el que espera antes que lo empiecen a reparar.
5. Costo promedio por hora debido a pérdidas de producción.
"""

# ╔═╡ dd942e15-621e-4354-a876-c312e35af01b
md"""
Vamos a definir como $\lambda$ a la tasa de fallas por hora de los motores. Y $\mu$ a la tasa de reparaciones por hora que realiza el técnico.

Por lo cual tendríamos:
```math
\begin{align}
	\lambda &= 6\\
	\mu &= 8
\end{align}
```
"""

# ╔═╡ 243f039c-ec54-11f1-06a0-171c4fc12de8
begin
	λ = 6
	μ = 8
end;

# ╔═╡ cbe11806-ffee-46ea-9ab6-1f94018a19f4
md"""
Para generar los valores de las variables aleatorias exponenciales crearemos la función `exp(λ₀)`, que tomará como parámetro la tasa.

Generaremos primero un número aleatorio `u` tal que $u\in(0,1]$. Luego calcularemos:
```math
x = -\frac{1}{\lambda}\ln(1-u)
```
Y retornaremos $x$.
"""

# ╔═╡ 88cfefbf-271b-4d34-9934-7292d703950f
function exp(λ₀)
	u = rand()
	return -(1/λ₀)*log(1-u)
end

# ╔═╡ 789c78f4-24a0-4a02-85a7-58d514bd0d0d
function simulacion(λ, μ; T = 1000000.0, gen = exp)
	# Estado
	t = 0 			# tiempo inicial
	n = 0    		# motores fuera de servicio
	tₙ = exp(λ) 	# tiempo para la próxima falla
	tₛ = Inf    	# tiempo para que salga el actual
					# no hay nadie, por eso es infinito
	# La Cola
	cola = Float64[]
	sₗ = 0 			# tiempo de llegada del motor en mantenimiento
	sₐ = 0 			# tiempo de mantenimiento del motor actual
	# Contadores
	tₗ = 0 			# tiempo libre del técnico
	s₃ = 0 			# tiempo con tres o más motores fuera de servicio
	tₜ = 0 			# tiempo de motores fuera de servicio
	tₑ = 0 			# tiempo en espera de reparación
	sₛ = 0 			# tiempo total de servicio del técnico
	Tₛ = 0 			# tiempo total en el sistema
	Tₑ = 0 			# timepo total en espera
	mᵣ = 0 			# número de motores reparados por el técnico
	mₑ = 0 			# número de motores que el técnico ha empezado
	mₜ = 0 			# número total de motores fuera de servicio

	while t < T
		# el siguiente tiempo será el menor entre
		# el tiempo para la próxima falla, el tiempo para que esté listo el motor actual y el tiempo final
		Δt = min(tₙ, tₛ, T)
		δt = Δt - t

		if n == 0
			tₗ += δt 	# sumamos si el técnico está libre
		elseif n ≥ 3
			s₃ += δt 	# sumamos si hay más de tres motores
		end

		tₜ += n * δt 	# sumamos tiempo por cada motor

		if n > 1 		
			tₑ += (n - 1) * δt 	# sumamos tiempo en espera si hay en espera
		end

		t = Δt

		# la simulación terminó
		if t ≥ T
			break
		end
		# lo próximo es una llegada
		if tₙ ≤ tₛ
			n += 1
			mₜ += 1
			tₙ = t + exp(λ)		# próxima falla
			if n == 1 			# técnico libre, pasa directo
				sₗ = t 			# tiempo de llegada
				mₑ += 1 		# ha iniciado uno más
				sₐ = exp(μ)		# tiempo que tomará el motor actual
				tₛ = t + sₐ 	# tiempo en que saldrá el motor actual
			else
				push!(cola, t)	# se va a la cola
			end
		else 					# alguien sale
			Tₛ += t - sₗ 		# se suma el tiempo que ha estado en el sistema
								# pues ya va de salida
			sₛ += sₐ 			# suma de tiempo del técnico trabajando
			mᵣ += 1 			# el técnico reparó uno más
			n -= 1 				# hay uno menos en el sistema
			if n > 0 			# que pase el siguiente
				sₗ = popfirst!(cola)
				Tₑ += t - sₗ
				mₑ += 1 		# ha iniciado uno más
				sₐ = exp(μ)		# tiempo que tomará el motor actual
				tₛ = t + sₐ 	# tiempo en que saldrá el motor actual
			else
				tₛ = Inf
			end
		end
	end
	return (;P_desocupado = tₗ/T, P_mas3 = s₃/T, motores_prom = tₜ/T, motores_espera_prom = tₑ/T, tiempo_motores_fuera_sercio = Tₛ/mₑ, tiempo_espera_prom = Tₑ/mᵣ)
end

# ╔═╡ 07ff6510-4115-4fbc-a439-d967d95df179
begin
	r = simulacion(λ, μ)
	println("Probabilidad que el técnico esté desocupado: $(round(r.P_desocupado, digits=5))")
	println("Probabilidad que al menos 3 motores estén fuera de servicio: $(round(r.P_mas3, digits=5))")
	println("Número promedio de motores fuera de servicio: $(round(r.motores_prom, digits=5))")
	println("Número promedio de motores en espera a ser reparados: $(round(r.motores_espera_prom, digits=5))")
	println("Tiempo promedio fuera de servicio: $(round(r.tiempo_motores_fuera_sercio, digits=5))")
	println("Tiempo promedio de espera a ser reparado: $(round(r.tiempo_espera_prom, digits=5))")
	println("Costo promedio por hora: \$$(round(10 * r.motores_prom, digits=2))")
end

# ╔═╡ 00000000-0000-0000-0000-000000000001
PLUTO_PROJECT_TOML_CONTENTS = """
[deps]
Random = "9a3f8284-a2c9-5f02-9a11-845980a1fd5c"
"""

# ╔═╡ 00000000-0000-0000-0000-000000000002
PLUTO_MANIFEST_TOML_CONTENTS = """
# This file is machine-generated - editing it directly is not advised

julia_version = "1.11.6"
manifest_format = "2.0"
project_hash = "fa3e19418881bf344f5796e1504923a7c80ab1ed"

[[deps.Random]]
deps = ["SHA"]
uuid = "9a3f8284-a2c9-5f02-9a11-845980a1fd5c"
version = "1.11.0"

[[deps.SHA]]
uuid = "ea8e919c-243c-51af-8825-aaa63cd721ce"
version = "0.7.0"
"""

# ╔═╡ Cell order:
# ╟─1b793f1a-bf8c-4b98-8371-fd43048d1fd5
# ╟─ff531fc6-5c0d-495c-862f-e3fda24923cd
# ╟─dd942e15-621e-4354-a876-c312e35af01b
# ╠═243f039c-ec54-11f1-06a0-171c4fc12de8
# ╟─cbe11806-ffee-46ea-9ab6-1f94018a19f4
# ╠═88cfefbf-271b-4d34-9934-7292d703950f
# ╠═789c78f4-24a0-4a02-85a7-58d514bd0d0d
# ╠═07ff6510-4115-4fbc-a439-d967d95df179
# ╟─00000000-0000-0000-0000-000000000001
# ╟─00000000-0000-0000-0000-000000000002
