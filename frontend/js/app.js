// API Base URL
const API_BASE = 'http://localhost:8081/api';

// State
let selectedMedicine = null;
let currentPrescription = [];
let searchTimeout = null;

// DOM Elements
const medicineSearch = document.getElementById('medicineSearch');
const searchResults = document.getElementById('searchResults');
const selectedMedicineDiv = document.getElementById('selectedMedicine');
const dosageInputs = document.getElementById('dosageInputs');
const dosageAmount = document.getElementById('dosageAmount');
const dosageUnit = document.getElementById('dosageUnit');
const frequency = document.getElementById('frequency');
const addMedicineBtn = document.getElementById('addMedicineBtn');
const prescriptionList = document.getElementById('prescriptionList');
const actionButtons = document.getElementById('actionButtons');
const validateBtn = document.getElementById('validateBtn');
const submitBtn = document.getElementById('submitBtn');
const clearBtn = document.getElementById('clearBtn');
const patientId = document.getElementById('patientId');
const validationSection = document.getElementById('validationSection');
const validationResults = document.getElementById('validationResults');
const loadHistoryBtn = document.getElementById('loadHistoryBtn');
const prescriptionHistory = document.getElementById('prescriptionHistory');

// Event Listeners
medicineSearch.addEventListener('input', handleMedicineSearch);
addMedicineBtn.addEventListener('click', handleAddMedicine);
validateBtn.addEventListener('click', handleValidate);
submitBtn.addEventListener('click', handleSubmit);
clearBtn.addEventListener('click', handleClear);
loadHistoryBtn.addEventListener('click', loadPrescriptionHistory);

// Medicine Search with Autocomplete
async function handleMedicineSearch(e) {
    const query = e.target.value.trim();
    
    if (query.length < 2) {
        searchResults.classList.remove('active');
        return;
    }
    
    // Debounce search
    clearTimeout(searchTimeout);
    searchTimeout = setTimeout(async () => {
        try {
            const response = await fetch(`${API_BASE}/medicines/search?query=${encodeURIComponent(query)}`);
            const medicines = await response.json();
            
            displaySearchResults(medicines);
        } catch (error) {
            console.error('Search error:', error);
            showNotification('Search failed', 'error');
        }
    }, 300);
}

function displaySearchResults(medicines) {
    if (medicines.length === 0) {
        searchResults.innerHTML = '<div class="search-result-item">No medicines found</div>';
        searchResults.classList.add('active');
        return;
    }
    
    searchResults.innerHTML = medicines.map(med => `
        <div class="search-result-item" onclick="selectMedicine('${med.id}', '${med.name}')">
            <strong>${med.name}</strong> (${med.id})
        </div>
    `).join('');
    
    searchResults.classList.add('active');
}

function selectMedicine(id, name) {
    selectedMedicine = { id, name };
    selectedMedicineDiv.textContent = `${name} (${id})`;
    medicineSearch.value = '';
    searchResults.classList.remove('active');
    dosageInputs.style.display = 'block';
    dosageAmount.focus();
}

function handleAddMedicine() {
    if (!selectedMedicine) {
        showNotification('Please select a medicine first', 'warning');
        return;
    }
    
    const amount = parseFloat(dosageAmount.value);
    const unit = dosageUnit.value;
    const freq = parseInt(frequency.value);
    
    if (!amount || amount <= 0) {
        showNotification('Please enter a valid dosage amount', 'warning');
        return;
    }
    
    if (!freq || freq < 1) {
        showNotification('Please enter a valid frequency', 'warning');
        return;
    }
    
    // Check for duplicates
    if (currentPrescription.some(item => item.medicineId === selectedMedicine.id)) {
        showNotification('This medicine is already in the prescription', 'warning');
        return;
    }
    
    const prescriptionItem = {
        medicineId: selectedMedicine.id,
        medicineName: selectedMedicine.name,
        dosage: {
            amount: amount,
            unit: unit
        },
        frequency: freq
    };
    
    currentPrescription.push(prescriptionItem);
    renderPrescriptionList();
    resetMedicineInput();
    showNotification('Medicine added to prescription', 'success');
}

function renderPrescriptionList() {
    if (currentPrescription.length === 0) {
        prescriptionList.innerHTML = '<p class="empty-message">No medicines added yet</p>';
        actionButtons.style.display = 'none';
        validationSection.style.display = 'none';
        return;
    }
    
    prescriptionList.innerHTML = currentPrescription.map((item, index) => `
        <div class="prescription-item">
            <div class="prescription-item-info">
                <h4>${item.medicineName}</h4>
                <div class="prescription-item-details">
                    Dosage: ${item.dosage.amount} ${item.dosage.unit} | 
                    Frequency: ${item.frequency}x per day
                </div>
            </div>
            <button class="prescription-item-remove" onclick="removeMedicine(${index})">
                Remove
            </button>
        </div>
    `).join('');
    
    actionButtons.style.display = 'flex';
}

function removeMedicine(index) {
    currentPrescription.splice(index, 1);
    renderPrescriptionList();
    showNotification('Medicine removed', 'success');
}

function resetMedicineInput() {
    selectedMedicine = null;
    selectedMedicineDiv.textContent = 'No medicine selected';
    dosageInputs.style.display = 'none';
    dosageAmount.value = '';
    frequency.value = '1';
    dosageUnit.value = 'mg';
}

async function handleValidate() {
    if (!validateInputs()) return;
    
    showLoading(validationResults);
    validationSection.style.display = 'block';
    
    const medicines = currentPrescription.map(item => ({
        id: item.medicineId,
        name: item.medicineName,
        description: item.description || '',
        dosage: {
            amount: item.dosage.amount,
            unit: item.dosage.unit,
            frequency: item.frequency
        }
    }));

    const prescriptionRequest = {
        patientId: patientId.value.trim(),
        medicines
    };
    
    try {
        const response = await fetch(`${API_BASE}/prescription/validate`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify(prescriptionRequest)
        });
        
        if (!response.ok) {
            throw new Error('Validation failed');
        }
        
        const result = await response.json();
        displayValidationResults(result);
    } catch (error) {
        console.error('Validation error:', error);
        validationResults.innerHTML = `
            <div class="validation-error">
                <h3>⚠️ Validation Error</h3>
                <p>Unable to validate prescription. The MediCore engine may be unavailable.</p>
                <p><small>${error.message}</small></p>
            </div>
        `;
    }
}

function displayValidationResults(result) {
    if (!result.conflicts || result.conflicts.length === 0) {
        validationResults.innerHTML = `
            <div class="validation-success">
                <h3>✅ No Conflicts Detected</h3>
                <p>The prescription appears safe. All medicines can be prescribed together.</p>
            </div>
        `;
        return;
    }
    
    const conflictsHtml = result.conflicts.map(conflict => `
        <div class="conflict-item">
            <span class="conflict-severity severity-${conflict.severity}">${conflict.severity}</span>
            <h4>${conflict.medicine1} + ${conflict.medicine2}</h4>
            <p>${conflict.description}</p>
        </div>
    `).join('');
    
    validationResults.innerHTML = `
        <div class="validation-warning">
            <h3>⚠️ ${result.conflicts.length} Conflict(s) Detected</h3>
            ${conflictsHtml}
        </div>
    `;
}

async function handleSubmit() {
    if (!validateInputs()) return;
    
    if (!confirm('Submit this prescription?')) return;
    
    const medicines = currentPrescription.map(item => ({
        id: item.medicineId,
        name: item.medicineName,
        description: item.description || '',
        dosage: {
            amount: item.dosage.amount,
            unit: item.dosage.unit,
            frequency: item.frequency
        }
    }));

    const prescriptionRequest = {
        patientId: patientId.value.trim(),
        medicines
    };
    
    try {
        const response = await fetch(`${API_BASE}/prescription`, {
            method: 'POST',
            headers: {
                'Content-Type': 'application/json'
            },
            body: JSON.stringify(prescriptionRequest)
        });
        
        if (!response.ok) {
            throw new Error('Submission failed');
        }
        
        const result = await response.json();
        showNotification(`Prescription ${result.id} submitted successfully!`, 'success');
        handleClear();
        validationResults.innerHTML = `
            <div class="validation-success">
                <h3>✅ Prescription Submitted</h3>
                <p>Prescription ID: <strong>${result.id}</strong></p>
                <p>Patient: ${result.patientId}</p>
                <p>Created: ${new Date(result.createdAt).toLocaleString()}</p>
            </div>
        `;
        validationSection.style.display = 'block';
    } catch (error) {
        console.error('Submission error:', error);
        showNotification('Failed to submit prescription', 'error');
    }
}

function handleClear() {
    if (currentPrescription.length > 0) {
        if (!confirm('Clear all medicines from prescription?')) return;
    }
    
    currentPrescription = [];
    renderPrescriptionList();
    resetMedicineInput();
    patientId.value = '';
    validationSection.style.display = 'none';
    showNotification('Prescription cleared', 'success');
}

async function loadPrescriptionHistory() {
    showLoading(prescriptionHistory);
    
    try {
        const response = await fetch(`${API_BASE}/prescription`);
        
        if (!response.ok) {
            throw new Error('Failed to load history');
        }
        
        const prescriptions = await response.json();
        
        if (prescriptions.length === 0) {
            prescriptionHistory.innerHTML = '<p class="empty-message">No prescriptions found</p>';
            return;
        }
        
        prescriptionHistory.innerHTML = prescriptions.map(presc => `
            <div class="history-item">
                <div class="history-item-header">
                    <div>
                        <strong>ID:</strong> ${presc.id}<br>
                        <strong>Patient:</strong> ${presc.patientId}
                    </div>
                    <div>
                        ${new Date(presc.createdAt).toLocaleDateString()}
                    </div>
                </div>
                <div class="history-item-medicines">
                    <strong>Medicines:</strong> ${presc.items.map(item => 
                        `${item.medicineName} (${item.dosage.amount}${item.dosage.unit}, ${item.frequency}x/day)`
                    ).join(', ')}
                </div>
            </div>
        `).join('');
        
    } catch (error) {
        console.error('History error:', error);
        prescriptionHistory.innerHTML = `
            <div class="validation-error">
                <p>Failed to load prescription history</p>
            </div>
        `;
    }
}

function validateInputs() {
    if (!patientId.value.trim()) {
        showNotification('Please enter a patient ID', 'warning');
        patientId.focus();
        return false;
    }
    
    if (currentPrescription.length === 0) {
        showNotification('Please add at least one medicine', 'warning');
        return false;
    }
    
    return true;
}

function showLoading(element) {
    element.innerHTML = `
        <div class="loading">
            <div class="spinner"></div>
            <p>Loading...</p>
        </div>
    `;
}

function showNotification(message, type) {
    // Simple console notification - could be enhanced with toast notifications
    console.log(`[${type.toUpperCase()}] ${message}`);
    
    // Create a simple alert-style notification
    const notification = document.createElement('div');
    notification.className = `validation-${type === 'success' ? 'success' : type === 'warning' ? 'warning' : 'error'}`;
    notification.style.cssText = 'position: fixed; top: 20px; right: 20px; z-index: 9999; max-width: 300px; padding: 15px; border-radius: 8px; box-shadow: 0 5px 15px rgba(0,0,0,0.3);';
    notification.textContent = message;
    
    document.body.appendChild(notification);
    
    setTimeout(() => {
        notification.remove();
    }, 3000);
}

// Close search results when clicking outside
document.addEventListener('click', (e) => {
    if (!medicineSearch.contains(e.target) && !searchResults.contains(e.target)) {
        searchResults.classList.remove('active');
    }
});

console.log('MediMate app initialized');
